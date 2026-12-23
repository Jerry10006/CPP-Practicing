//                                 |~~~~~~~|
//                                 |       |
//                                 |       |
//                                 |       |
//                                 |       |
//                                 |       |
//      |~.\\\_\~~~~~~~~~~~~~~xx~~~         ~~~~~~~~~~~~~~~~~~~~~/_//;~|
//      |  \  o \_         ,XXXXX),                         _..-~ o /  |
//      |    ~~\  ~-.     XXXXX`)))),                 _.--~~   .-~~~   |
//       ~~~~~~~`\   ~\~~~XXX' _/ ';))     |~~~~~~..-~     _.-~ ~~~~~~~
//                `\   ~~--`_\~\, ;;;\)__.---.~~~      _.-~
//                  ~-.       `:;;/;; \          _..-~~
//                     ~-._      `''        /-~-~
//                         `\              /  /
//                           |         ,   | |
//                            |  '        /  |
//                             \/;          |
//                              ;;          |
//                              `;   .       |
//                              |~~~-----.....|
//                             | \             \
//                            | /\~~--...__    |
//                            (|  `\       __-\|
//                            ||    \_   /~    |
//                            |)     \~-'      |
//                             |      | \      '
//                             |      |  \    :
//                              \     |  |    |
//                               |    )  (    )
//                                \  /;  /\  |
//                                |    |/   |
//                                |    |   |
//                                 \  .'  ||
//                                 |  |  | |
//                                 (  | |  |
//                                 |   \ \ |
//                                 || o `.)|
//                                 |`\\\\) |
//                                 |       |
//                                 |       |
//    ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//
//                      耶穌保佑                永無 BUG




#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <unordered_map>
#include <chrono>
#include <cmath>
#include <numeric>
using namespace std;
using ll = long long;

#define pii pair<int, int>

bool check(string a, string b)
{
    if (a.size() > b.size()) swap(a, b);
    int delta = b.size() - a.size();
    for (int i = 0; i < delta; i++) a = "0" + a;

    int change = 0;
    char an, bn;

    for (int i = 0; i < b.size(); i++)
    {
        if (a[i] == b[i]) continue;
        if (change == 0)
        {
            an = a[i], bn = b[i];
            change = 1;
            continue;
        }
        if (change == 1)
        {
            if (an == b[i] && bn == a[i])
            {
                change = 2;
            }
            else
            {
                return false;
            }
            continue;
        }
        if (change == 2) return false;
    }

    if (change == 1) return false;

    return true;
}

struct DSU
{
    vector<int> parent, sz;
    int N;

    DSU(int n)
    {
        N = n;
        parent.resize(N + 1);
        sz.resize(N + 1, 1);
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int a)
    {
        if (parent[a] == a) return a;
        return parent[a] = find(parent[a]);
    }

    bool unite(int a, int b)
    {
        a = find(a), b = find(b);
        if (a == b) return false;

        if (sz[a]  < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<string> nums(N);

    for (auto& n: nums) cin >> n;

    DSU dsu(N);
    int cnt = N, MAX = 1;


    for (int i = 0; i < N; i++)
    {
        for (int j = i + 1; j < N; j++)
        {
            if (check(nums[i], nums[j]))
            {
                if (dsu.unite(i, j))
                {
                    cnt--;
                }
            }
        }
    }


    for (int i = 0; i < N; i++)
    {
        MAX = max(MAX, dsu.sz[i]);
    }

    cout << cnt << " " << MAX;
}
