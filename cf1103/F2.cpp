#include <algorithm>
#include<bits/stdc++.h>
#include <utility>
using namespace std;
using ll = long long;

const ll mod = 1e9+7;
int a[100010];
int dp[100010][37][19];
int xi, n;
vector<pair<int, int>> ri;
vector<int> primes;
vector<vector<pair<int, int>>> qi, adef; //qi[i] = {id, cnt} of prime valued of `pr[i]`

void defactor(int num, vector<pair<int, int>> &target)
{
    int lim = sqrt(num) + 1;
    for (int i = 2; i <= lim; i++) {
        int cnt = 0;
        while (num % i == 0) {
            num = num / i;
            cnt++;
        }
        if (cnt) {
            target.push_back(make_pair(i, cnt));
        }
    }
    if (num > 1) {
        target.push_back(make_pair(num, 1));
    }
    return;
}

void clean() {
    ri.clear();
    primes.clear();
    qi.clear();
    adef.clear();
}

void solve() {
    for (auto i : ri) {
        if (!std::binary_search(primes.begin(), primes.end(), i.first)) {
            cout << 0 << endl;
            clean();
            return;
        }
    }
    // build qi
    qi.resize(primes.size());
    for (int i = 1; i <= n; i++) {
        for (const auto& aiq : adef[i - 1]) {
            auto j = std::lower_bound(primes.begin(), primes.end(), aiq.first);
            qi[j - primes.begin()].push_back(make_pair(i, aiq.second));
        }
    }
    
    ll ans = 1;
    for (int i = 0; i < primes.size(); i++) {
        auto rid = lower_bound(ri.begin(), ri.end(), make_pair(primes[i], 0));
        if ((rid != ri.end()) && (rid->first == primes[i])) {
            // printf("searching %d\n", primes[i]);
            // get the max expotential 
            int u_lim = 0, r_exp = rid->second;
            // go DP
            dp[0][0][0] = 1;
            for (int j = 1; j <= qi[i].size(); j++) {
                int M_exp = qi[i][j - 1].second;
                u_lim = max(u_lim, M_exp + r_exp);
                for (int k = 0; k <= u_lim; k++) { // sum of current selected expotentials
                    for (int w = 0; w <= M_exp && k+w <= u_lim; w++) {
                        // update dp[j][k+w][...] with discussion of 3rd dim [max_exp]
                        for (int l = w + 1; l <= u_lim - r_exp; l++) {
                            dp[j][k+w][l] = (dp[j][k+w][l] + dp[j - 1][k][l]) % mod;
                        }
                        // if l == w then we could use prior 3rd dim < w
                        for (int l = 0; l <= w; l++) {
                            dp[j][k+w][w] = (dp[j][k+w][w] + dp[j - 1][k][l]) % mod;
                        }
                    }
                }
            }
            int tmp = 0, j = qi[i].size();
            for (int k = r_exp; k <= u_lim; k++) {
                // printf("adding prime %d's dp[%d][%d]=%d\n", primes[i], k, k - r_exp, dp[j][k][k - r_exp]);
                tmp = (tmp + dp[j][k][k - r_exp]) % mod;
            }
            ans = 1LL * ans * tmp % mod;
            // clean
            for (int j = 0; j <= qi[i].size(); j++) {
                memset(dp[j], 0, sizeof(dp[j]));
            }
        } 
        else {
            // sum up all non-ri qis
            int tmp = 1;
            for (auto i : qi[i]) {
                tmp = (tmp + i.second);
            }
            ans = 1LL * ans * tmp % mod;
        }
    }
    cout << ans << endl;
    clean();
}

int main() {
    int t; cin >> t;
    while (t--) {
        cin >> n >> xi;
        defactor(xi, ri);
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            vector<pair<int, int>> de;
            defactor(a[i], de);
            for (auto j : de) {
                primes.push_back(j.first);
            }
            adef.push_back(de);
        }
        std::sort(primes.begin(), primes.end());
        primes.erase(unique(primes.begin(), primes.end()), primes.end());
        solve();
    }
}

/*
F2. Elections in Saransk (hard version)

题意：每个人从 a_i 的因子里选一个 p_i，问有多少个数组 p 满足 x * lcm(p) = prod(p)。
n <= 1e5，x, a_i <= 5e5。

1. 按质数拆开

对某个质数 q，记 e_i = v_q(p_i)，满足 0 <= e_i <= v_q(a_i)，再记 r = v_q(x)。
lcm 在 q 上的指数是 max e_i，乘积在 q 上的指数是 sum e_i，所以原式等价于对每个 q 都有
    sum e_i - max e_i = r
各个质数之间互相独立，答案就是每个质数的方案数相乘。
如果 x 的某个质因子在所有 a_i 里都没出现，就凑不出 r，答案是 0。

可以用 x = 2 理解一下：(2*5, 2*7) 的指数是 (1, 1)，和是 2、最大值是 1，差正好是 1；
(2^2*3, 2*7) 的指数是 (2, 1)，差也是 1，同样合法。
也就是说，"除掉最大的那一份以外，剩下的指数加起来正好等于 x 的指数"。
同一个 a_i 里的 2^2 自己凑不出这个差，因为只有一个人时 sum = max。

2. q 不整除 x（r = 0）

sum - max = 0 说明最多只有一个人的指数不为 0。全选 0 算 1 种；
如果让第 i 个人非零，他的指数可以取 1..v_q(a_i)。所以方案数是
    1 + sum v_q(a_i)
F1 里每个人的指数都是 1，这时就退化成 1 + cnt。
注意样例里不整除 x 的质数指数恰好都是 1，所以测不出这里写成 cnt + 1 的错误。

3. q 整除 x（r > 0）

只看含 q 的那些 a_i（不含 q 的只能选 0，不影响结果），设一共有 cnt 个，第 j 个的指数上限是 M_j。
dp[j][s][m] 表示处理完前 j 个、指数和为 s、最大值为 m 的方案数，初值 dp[0][0][0] = 1。
第 j 个人选 w (0 <= w <= M_j) 时：
    m > w：dp[j][s+w][m] += dp[j-1][s][m]
    m <= w：dp[j][s+w][w] += sum_{m' <= w} dp[j-1][s][m']
最后的答案是 sum_m dp[cnt][m+r][m]。

4. 剪枝和数组大小

选一个 w 之后，新的 (s - m) = (s - m) + min(m, w)，只增不减。
所以一旦 s - m > r，这个状态以后再也回不到 r，可以直接丢掉。
又因为 m 不超过前 j 个数的最大指数，有用的状态一定满足
    s <= m + r <= max(M_1..M_j) + r = u_lim
转移时只保留 s + w <= u_lim 的部分就行。
a_i, x <= 5e5，所以单个质数的指数最多是 18（2^18 = 262144），s <= 36，开 dp[][37][19] 就够了。

5. 复杂度

分解质因数是 O(n * sqrt(A))。x 最多有 6 个不同的质因子（2*3*5*7*11*13*17 > 5e5），
每个元素的 DP 代价是 O(u_lim * M_j * maxM)，最坏情况大约 1e5 * 37 * 19 * 19。
*/
