#include "Graph.hpp"


const vector<string> vertices = {"张三", "李四", "王五", "赵六", "周七"};
struct Edge
{
    int from, to, weight;
};
const vector<Edge> edges = {{0, 1, 100}, {0, 2, 200}, {2, 3, 30}, {2, 4, 30}};

int main()
{
    matrix::Graph<string, int, INT_MAX, false> g(vertices.data(), vertices.size());
    for (size_t i = 0; i < edges.size(); ++i)
    {
        g.AddEdge(vertices[edges[i].from], vertices[edges[i].to], edges[i].weight);
    }

    cout << "\n无向网的邻接矩阵（- 表示无边）：" << endl;
    g.Print();
    cout << "DFS：" << endl;
    g.DFS(vertices[0]);
    cout << "BFS：" << endl;
    g.BFS(vertices[0]);
    return 0;
}