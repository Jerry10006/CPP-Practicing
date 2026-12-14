#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <unordered_map>
#include <chrono>
#include <cmath>
using namespace std;
using ll =long long;

#define pii pair<int, int>

int N, Q;
vector<int> nums;

struct ST
{
    int N;
    const int LOG = 30;
    vector<vector<int>> st;
    vector<int> lg;

    ST(int n, vector<int>& nums)
    {
        N = n;
        lg.resize(N + 1);
        st.resize(N + 1, vector<int>(LOG));
        for (int i = 0; i < N; i++)
        {
            st[i][0] = nums[i];
        }

        for (int j = 1; j < LOG; j++)
        {
            for (int i = 0; i + (1 << j) <= N; i++)
            {
                st[i][j] = min(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
            }
        }

        lg[1] = 0;
        for (int i = 2; i <= N; i++)
        {
            lg[i] = lg[i / 2] + 1;
        }
    }

    ll query(int l, int r)
    {
        int k = lg[r - l + 1];
        return min(st[l][k], st[r - (1 << k) + 1][k]);
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    cin >> N >> Q;
    nums.resize(N);
    for (auto& n: nums) cin >> n;

    ST st(N, nums);

    for (int i = 0; i < Q; i++)
    {
        int l, r;
        cin >> l >> r;
        cout << st.query(l, r - 1) << "\n";
    }
    return 0;
}


