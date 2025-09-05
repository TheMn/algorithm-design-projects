#include <bits/stdc++.h>
using namespace std;

int n, m;
const int mxn=1.e5;
vector<int> g[mxn];
vector<int> bg[mxn];
int comps;
short used[mxn];
bool its_out[mxn];

/**
 * @brief Performs a forward breadth-first search (BFS) on the graph.
 *
 * This function traverses the graph starting from vertex `v`, marking all reachable
 * nodes in the `used` array.
 *
 * @param v The starting vertex for the BFS.
 */
void bfs(int v)
{
    queue<int> q;
    used[v]++;
    q.push(v);
    while(q.size())
    {
        v = q.front();
        q.pop();
        for(int i = 0; i < g[v].size(); i++)
        {
            int u = g[v][i];
            if (used[u] >= 1)
                continue;
            used[u]++;
            q.push(u);
        }
    }
}

/**
 * @brief Performs a backward breadth-first search (BFS) on the graph.
 *
 * This function traverses the graph using the reversed edges (stored in `bg`),
 * starting from vertex `v`. It marks all nodes that can reach `v`.
 *
 * @param v The starting vertex for the backward BFS.
 */
void sfb(int v)
{
    queue<int> q;
    used[v]++;
    q.push(v);
    while(q.size())
    {
        v = q.front();
        q.pop();
        for(int i = 0; i < bg[v].size(); i++)
        {
            int u = bg[v][i];
            if(used[u] != 1)
                continue;
            used[u]++;
            q.push(u);
        }
    }
}

/**
 * @brief Prints the `used` array to standard output.
 *
 * This is a helper function for debugging, which prints the contents of the `used`
 * array.
 */
void show_used(){
    for(int i=0; i<n; i++)
        cout << used[i];
    cout << endl;
}

/**
 * @brief The main function.
 *
 * Reads a directed graph from standard input, then finds the strongly connected
 * components using a forward and backward BFS approach (Kosaraju's algorithm).
 * It writes performance data to a file.
 *
 * @return 0 on successful execution.
 */
int main()
{
    cin >> n >> m;
    for(int i=0, a, b; i<m; i++)
    {
        cin >> a >> b;
        g[a].push_back(b);
        bg[b].push_back(a);
    }

    ofstream time_out("third/slide_time.txt", ios::app);
    clock_t Start = clock();

    for(int i=0; i<n; i++){
        if(its_out[i])
            continue;
        bfs(i);
        sfb(i);
        for(int j=0; j<n; j++){
            if(used[j] >= 2){
                its_out[j] = true;
                cout << j << ' ';
            }
        }
        fill(used, used+n, 0);
        cout << '\n';
    }
    time_out << clock() - Start << '\n';
    return 0;
}
