#include <bits/stdc++.h>
using namespace std;

const int mxn = 1.e5;
vector<int> g[mxn];
stack<int> s;
bool in_stack[mxn];
int n, m, loc, cnt;
int index[mxn], lowlink[mxn];
int component[mxn];

/**
 * @brief Writes the component number of each vertex to a file.
 *
 * This function creates a file "third/color.txt" and writes the component number
 * for each vertex. This is used for visualization.
 */
void colorful(){
    ofstream color_out("third/color.txt", ios::out | ios::trunc);
    for(int i=0; i<n; i++)
        color_out << component[i] << endl;
}

/**
 * @brief Performs a depth-first search (DFS) to find strongly connected components.
 *
 * This is the core of Tarjan's algorithm. It performs a DFS from a given vertex,
 * maintaining discovery times and low-link values to identify strongly connected
 * components.
 *
 * @param v The vertex to start the DFS from.
 */
void dfs(int v)
{
    loc++;
    index[v] = loc;
    lowlink[v] = loc;
    s.push(v);
    in_stack[v] = true;
    for (int j=0; j<g[v].size(); j++)
    {
        int u = g[v][j];
        if (index[u] == 0)
        {
            dfs(u);
            lowlink[v] = min(lowlink[v], lowlink[u]);
        }
        else if (in_stack[u])
            lowlink[v] = min(lowlink[v], index[u]);
    }
    if (lowlink[v] == index[v])
    {
        int u = 0;
        do
        {
            u = s.top();
            s.pop();
            component[u] = cnt;
            in_stack[u] = false;
        }
        while (v != u && !s.empty());
        cnt++;
    }
}

/**
 * @brief Implements Tarjan's algorithm to find strongly connected components.
 *
 * This function initializes the necessary data structures and then iterates through
 * all vertices, calling `dfs` on any unvisited vertex to find the strongly connected
 * components of the graph.
 */
void tarjan()
{
    loc = 0;
    while (!s.empty())
        s.pop();
    for (int i=n; i>0; i--)
        in_stack[i] = lowlink[i] = index[i] = 0;
    cnt = 0;
    for (int i=n; i>0; i--)
        if (index[i] == 0)
            dfs(i);
}

/**
 * @brief The main function.
 *
 * Reads a directed graph from standard input, then finds the strongly connected
 * components using Tarjan's algorithm. It writes data for visualization and
 * performance measurement to files in the `third/` directory.
 *
 * @return 0 on successful execution.
 */
int main()
{
    ofstream vertex_edge("third/n+m.txt", ios::app);
    ofstream graph_out("third/in.txt", ios::out | ios::trunc);
    cin >> n >> m;
    vertex_edge << n+m << '\n';
    for(int i=0, x, y; i<m; i++)
    {
        cin >> x >> y;
        graph_out << x << ' ' << y << '\n';
        g[x].push_back(y);
    }

    ofstream time_out("third/tarjan_time.txt", ios::app);
    clock_t Start = clock();
    tarjan();
    time_out << clock() - Start << '\n';

    colorful();
    return 0;
}

