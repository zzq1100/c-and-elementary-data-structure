#include "graph.hpp"

const vector<string> vertices = {"张三", "李四", "王五", "赵六", "周七"};
struct Edge
{
    int from, to, weight;
};
const vector<Edge> edges = {{0, 1, 100}, {0, 2, 200}, {2, 3, 30}, {2, 4, 30}};

int main()
{
    LinkTable::Graph<string, int, false> g(vertices.data(), vertices.size());
    for (size_t i = 0; i < edges.size(); ++i)
    {
        g.AddEdge(vertices[edges[i].from], vertices[edges[i].to], 1);
    }

    cout << "\n无向图的邻接表：" << endl;
    g.Print();
    cout << "DFS（按邻接链表顺序）：" << endl;
    g.DFS(vertices[0]);
    return 0;
}
