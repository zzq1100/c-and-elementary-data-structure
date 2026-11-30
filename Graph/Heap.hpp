#pragma once

#include <iostream>
#include <cstdlib>
#include <vector>

typedef int HDataType;
typedef char BTDataType;

class BTreeNode
{
public:
    BTreeNode(BTDataType data)
        : _data(data), _left(nullptr), _right(nullptr)
    {
    }

    // 静态接口允许传入空树；创建和复制得到的树由 BTDestroy 释放。
    static BTreeNode *BTCreate();
    static BTreeNode *BTCopy(const BTreeNode *root);
    static void BTDestroy(BTreeNode *&root);
    static void BTPrevOrder(const BTreeNode *root);
    static void BTInOrder(const BTreeNode *root);
    static void BTPostOrder(const BTreeNode *root);
    static void BTLevelOrder(const BTreeNode *root);
    static void BTInOrderNonR(const BTreeNode *root);
    static int BTDepth(const BTreeNode *root);
    static int BTSize(const BTreeNode *root);

    BTreeNode(const BTreeNode &) = delete;
    BTreeNode &operator=(const BTreeNode &) = delete;

private:
    BTDataType _data;
    BTreeNode *_left;
    BTreeNode *_right;
};

class Heap
{
public:
    Heap();
    ~Heap();

    void HeapInit(const HDataType *a, int n); // 向上调整建堆
    void HeapPush(HDataType x);
    void HeapPop();
    int HeapSize();
    HDataType HeapTop();
    bool HeapEmpty();
    HDataType HeapPrint(int i);

    Heap(const Heap &) = delete;
    Heap &operator=(const Heap &) = delete;

private:
    void AdjustUp(HDataType *data, int size);
    void AdjustDown(HDataType *data, int size);

private:
    HDataType *_data;
    int _size;
    int _capacity;
};

class HuffmanTree
{
    struct Node
    {
        int _weight;
        int _parent;
        int _left;
        int _right;

        Node(int weight, int left = -1, int right = -1)
            : _weight(weight), _parent(-1), _left(left), _right(right)
        {
        }
    };

public:
    HuffmanTree(const int *a, int n);
    void Print() const;
    int GetWPL() const;

private:
    std::vector<Node> _nodes;
    int _leafCount;
};
