#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int n;
int pi[200005];
int ST[22][200005];
int lg2v[200005];

int getMin(int l, int r) {
    int lgl = lg2v[(r - l + 1)];
    return min(ST[lgl][l], ST[lgl][r - (1 << lgl) + 1]);
}

void solve() {
    cin >> n;
    pi[1] = -1; pi[n + 2] = -2;
    ST[0][1] = -1; ST[0][n + 2] = -2;
    for (int i = 2; i <= n + 1; i++) {
        cin >> pi[i];
        ST[0][i] = pi[i];
    }

    // build st table
    int logN = lg2v[n + 2];
    for (int j = 1; j <= logN; j++) {
        for (int i = 1; i + (1 << j) - 1 <= n + 2; i++) {
            ST[j][i] = min(ST[j - 1][i], ST[j - 1][i + (1 << (j - 1))]);
        }
    }

    long long ans = n;
    // count only 2+ len ranges
    for (int i = 2; i <= n + 1; i++) {
        // case 1 (1<2<3)
        if (pi[i - 1] < pi[i] && pi[i] < pi[i + 1]) {
            int rpos = i + 1;
            int ul = lg2v[n + 2 - i - 1];
            while (ul >= 0) {
                if (rpos + (1 << ul) <= (n + 2))
                    if (getMin(rpos, rpos + (1 << ul)) > pi[i]) 
                        rpos += (1 << ul);
                ul--;
            }
            ans += (rpos - i);
            // printf("adding %d to [%d] : %d\n", rpos, i, rpos-i);
        }
        // case 2 (3>2>1)
        if (pi[i - 1] > pi[i] && pi[i] > pi[i + 1]) {
            int lpos = i - 1;
            int ul = lg2v[lpos - 1];
            while (ul >= 0) {
                if (lpos - (1 << ul) >= 1)
                    if (getMin(lpos - (1 << ul), lpos) > pi[i]) 
                        lpos -= (1 << ul);
                ul--;
            }
            ans += (i - lpos);
            // printf("adding %d to [%d] : %d\n", lpos, i, i-lpos);
        }
        if (pi[i - 1] > pi[i] && pi[i + 1] > pi[i]) {
            ans++;
        }
    }
    cout << ans << endl;
}

int main() {
    for (int i = 2; i <= 200004; i++) {
        lg2v[i] = lg2v[i / 2] + 1;
    }
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}
