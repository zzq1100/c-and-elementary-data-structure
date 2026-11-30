#include "graph.hpp"
#include "Heap.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// 整行校验输入，避免字母或 1abc 导致菜单异常。
int ReadChoice()
{
    string line;
    while (getline(cin, line))
    {
        istringstream in(line);
        int choice;
        char extra;
        if ((in >> choice) && !(in >> extra))
        {
            return choice;
        }
        cout << "请输入整数：";
    }
    return 0; 
}

void BinaryTreeExperiment()
{
    BTreeNode *root = nullptr;
    BTreeNode *copy = nullptr;
    try
    {
        while (true)
        {
            cout << "\n1. 创建二叉树\n2. 先序遍历输出结点值\n3. 中序遍历输出结点值"
                 << "\n4. 后序遍历输出结点值\n5. 层次遍历输出结点值\n6. 中序非递归遍历"
                 << "\n7. 复制二叉树\n8. 新二叉树的深度\n9. 新二叉树的结点个数"
                 << "\n0. 返回主菜单\n请选择：";
            int choice = ReadChoice();
            if (choice == 0)
            {
                BTreeNode::BTDestroy(root);
                BTreeNode::BTDestroy(copy);
                return;
            }
            if (choice < 1 || choice > 9)
            {
                cout << "无效选项。\n";
                continue;
            }
            if (choice == 1)
            {
                BTreeNode *newRoot = BTreeNode::BTCreate();
                BTreeNode::BTDestroy(root);
                root = newRoot;
                BTreeNode::BTDestroy(copy); 
                cout << "已创建二叉树。\n";
                continue;
            }
            if (!root)
            {
                cout << "请先选择 1 创建二叉树。\n";
                continue;
            }
            if (choice >= 2 && choice <= 4)
            {
                if (choice == 2)
                {
                    BTreeNode::BTPrevOrder(root);
                }
                else if (choice == 3)
                {
                    BTreeNode::BTInOrder(root);
                }
                else
                {
                    BTreeNode::BTPostOrder(root);
                }
            }
            else if (choice == 5)
            {
                BTreeNode::BTLevelOrder(root);
            }
            else if (choice == 6)
            {
                BTreeNode::BTInOrderNonR(root);
            }
            else if (choice == 7)
            {
                BTreeNode *newCopy = BTreeNode::BTCopy(root);
                BTreeNode::BTDestroy(copy);
                copy = newCopy;
                cout << "复制成功，新树先序：";
                BTreeNode::BTPrevOrder(copy);
            }
            else if (!copy)
            {
                cout << "请先选择 7 复制二叉树。";
            }
            else if (choice == 8)
            {
                cout << "新二叉树的深度：" << BTreeNode::BTDepth(copy);
            }
            else
            {
                cout << "新二叉树的结点个数：" << BTreeNode::BTSize(copy);
            }
            cout << '\n';
        }
    }
    catch (...)
    {
        BTreeNode::BTDestroy(root);
        BTreeNode::BTDestroy(copy);
        throw;
    }
}

void HuffmanExperiment()
{
    const int weights[] = {7, 19, 2, 6, 32, 3, 21, 10};
    HuffmanTree tree(weights, sizeof(weights) / sizeof(weights[0]));
    tree.Print();
    cout << "带权路径长度 WPL：" << tree.GetWPL() << endl;
}

const vector<string> vertices = {"张三", "李四", "王五", "赵六", "周七"};
struct Edge
{
    int from, to, weight;
};
const vector<Edge> edges = {{0, 1, 100}, {0, 2, 200}, {2, 3, 30}, {2, 4, 30}};

void MatrixExperiment()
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
}

void ListExperiment()
{
    // 无向图只关注邻接关系，统一使用 1 作为边权。
    LinkTable::Graph<string, int, false> g(vertices.data(), vertices.size());
    for (size_t i = 0; i < edges.size(); ++i)
    {
        g.AddEdge(vertices[edges[i].from], vertices[edges[i].to], 1);
    }

    cout << "\n无向图的邻接表：" << endl;
    g.Print();
    cout << "DFS（按邻接链表顺序）：" << endl;
    g.DFS(vertices[0]);
}

int main()
{

    while (true)
    {
        cout << "\n========== 数据结构实验 ==========\n"
             << "1. 二叉树及其常用操作\n2. 构造哈夫曼树\n"
             << "3. 无向网的邻接矩阵及 DFS、BFS\n4. 无向图的邻接表及 DFS\n"
             << "0. 退出\n请选择：";
        switch (ReadChoice())
        {
        case 1:
            BinaryTreeExperiment();
            break;
        case 2:
            HuffmanExperiment();
            break;
        case 3:
            MatrixExperiment();
            break;
        case 4:
            ListExperiment();
            break;
        case 0:
            return 0;
        default:
            cout << "无效选项，请重新选择。\n";
        }
    }
}
