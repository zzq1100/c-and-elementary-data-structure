#include "Heap.hpp"

#include <algorithm>
#include <climits>
#include <new>
#include <queue>
#include <stack>
#include <stdexcept>
#include <string>

using namespace std;

Heap::Heap()
    : _data(nullptr), _size(0), _capacity(0)
{
}

Heap::~Heap()
{
    free(_data);
    _size = _capacity = 0;
}

void Heap::AdjustUp(HDataType *data, int size)
{
    int child = size;
    int parent = (child - 1) / 2;

    while (child > 0)
    {
        if (data[child] < data[parent])
        {
            swap(data[child], data[parent]);
            child = parent;
            parent = (child - 1) / 2;
        }
        else
        {
            break;
        }
    }
}

// 向上调整建堆：先把数组整体拷进来，再从第 2 个元素开始逐个向上调整
// 时间复杂度 O(N*logN)，每次调整都是沿着一条路径走最多 logN 步
void Heap::HeapInit(const HDataType *a, int n)
{
    if (n < 0 || (a == nullptr && n > 0))
    {
        throw invalid_argument("无效的堆初始化参数");
    }
    if (n == 0)
    {
        _size = 0;
        return;
    }

    if (n > _capacity)
    {
        HDataType *newdata = (HDataType *)realloc(_data, sizeof(HDataType) * n);
        if (newdata == nullptr)
        {
            throw bad_alloc();
        }
        _data = newdata;
        _capacity = n;
    }

    for (int i = 0; i < n; i++)
    {
        _data[i] = a[i];
    }
    _size = n;

    // 从下标 1 开始，每个元素都向上调整一次，最终整棵完全二叉树构成小根堆
    for (int i = 1; i < _size; i++)
    {
        AdjustUp(_data, i);
    }
}

void Heap::HeapPush(HDataType x)
{
    if (_size == _capacity)
    {
        if (_capacity > INT_MAX / 2)
        {
            throw length_error("堆容量超出范围");
        }
        int newcapacity = _capacity == 0 ? 4 : _capacity * 2;
        HDataType *newdata = (HDataType *)realloc(_data, sizeof(HDataType) * newcapacity);
        if (newdata == nullptr)
        {
            throw bad_alloc();
        }
        _capacity = newcapacity;
        _data = newdata;
    }
    _data[_size++] = x;
    AdjustUp(_data, _size - 1);
}

HDataType Heap::HeapPrint(int i)
{
    if (i < 0 || i >= _size)
    {
        throw out_of_range("堆下标越界");
    }
    return _data[i];
}

void Heap::AdjustDown(HDataType *data, int size)
{
    int parent = 0;
    int child = parent * 2 + 1;
    while (child < size)
    {
        if (child + 1 < size && data[child + 1] < data[child])
        {
            child++;
        }
        if (data[parent] > data[child])
        {
            swap(data[parent], data[child]);
            parent = child;
            child = parent * 2 + 1;
        }
        else
        {
            break;
        }
    }
}

void Heap::HeapPop()
{
    if (HeapEmpty())
    {
        throw out_of_range("堆为空");
    }
    swap(_data[0], _data[_size - 1]);
    _size--;
    AdjustDown(_data, _size);
}

int Heap::HeapSize()
{
    return _size;
}

HDataType Heap::HeapTop()
{
    if (HeapEmpty())
    {
        throw out_of_range("堆为空");
    }
    return _data[0];
}

bool Heap::HeapEmpty()
{
    return _size == 0;
}

BTreeNode *BTreeNode::BTCreate()
{
    // A 的左孩子为 B；B 的孩子为 C、D；D 的孩子为 E、F；E 的右孩子为 G。
    BTreeNode *root = new BTreeNode('A');
    try
    {
        root->_left = new BTreeNode('B');
        BTreeNode *b = root->_left;
        b->_left = new BTreeNode('C');
        b->_right = new BTreeNode('D');
        b->_right->_left = new BTreeNode('E');
        b->_right->_right = new BTreeNode('F');
        b->_right->_left->_right = new BTreeNode('G');
    }
    catch (...)
    {
        BTDestroy(root);
        throw;
    }
    return root;
}

void BTreeNode::BTPrevOrder(const BTreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    cout << root->_data << " ";
    BTPrevOrder(root->_left);
    BTPrevOrder(root->_right);
}

void BTreeNode::BTInOrder(const BTreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    BTInOrder(root->_left);
    cout << root->_data << " ";
    BTInOrder(root->_right);
}

void BTreeNode::BTPostOrder(const BTreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    BTPostOrder(root->_left);
    BTPostOrder(root->_right);
    cout << root->_data << " ";
}

void BTreeNode::BTLevelOrder(const BTreeNode *root)
{
    if (!root)
    {
        return;
    }
    queue<const BTreeNode *> q;
    q.push(root);
    while (!q.empty())
    {
        const BTreeNode *p = q.front();
        q.pop();
        cout << p->_data << ' ';
        if (p->_left)
        {
            q.push(p->_left);
        }
        if (p->_right)
        {
            q.push(p->_right);
        }
    }
}

void BTreeNode::BTInOrderNonR(const BTreeNode *root)
{
    stack<const BTreeNode *> path;
    while (root || !path.empty())
    {
        // 栈保存尚未访问的祖先，先沿左分支走到底。
        while (root)
        {
            path.push(root);
            root = root->_left;
        }
        root = path.top();
        path.pop();
        cout << root->_data << ' ';
        root = root->_right;
    }
}

BTreeNode *BTreeNode::BTCopy(const BTreeNode *root)
{
    if (root == nullptr)
    {
        return nullptr;
    }
    BTreeNode *copy = new BTreeNode(root->_data);
    try
    {
        copy->_left = BTCopy(root->_left);
        copy->_right = BTCopy(root->_right);
    }
    catch (...)
    {
        BTDestroy(copy);
        throw;
    }
    return copy;
}

void BTreeNode::BTDestroy(BTreeNode *&root)
{
    if (root == nullptr)
    {
        return;
    }
    // 后序释放：先销毁孩子，再销毁父结点，最后置空调用者的指针。
    BTDestroy(root->_left);
    BTDestroy(root->_right);
    delete root;
    root = nullptr;
}

int BTreeNode::BTDepth(const BTreeNode *root)
{
    // 深度按层数计算：空树为 0，根结点为第 1 层。
    return root ? 1 + max(BTDepth(root->_left), BTDepth(root->_right)) : 0;
}

int BTreeNode::BTSize(const BTreeNode *root)
{
    return root ? 1 + BTSize(root->_left) + BTSize(root->_right) : 0;
}


HuffmanTree::HuffmanTree(const int *a, int n)
    : _leafCount(n)
{
    if (a == nullptr || n <= 0 || n > INT_MAX / 2)
    {
        throw invalid_argument("无效的哈夫曼树参数");
    }

    Heap heap;
    for (int i = 0; i < n; ++i)
    {
        if (a[i] < 0)
        {
            throw invalid_argument("权值不能为负数");
        }
        _nodes.push_back(Node(a[i]));
    }
    heap.HeapInit(a, n);

    while (heap.HeapSize() > 1)
    {
        int leftWeight = heap.HeapTop();
        heap.HeapPop();
        int rightWeight = heap.HeapTop();
        heap.HeapPop();
        if (leftWeight > INT_MAX - rightWeight)
        {
            throw overflow_error("合并权值超出 int 范围");
        }

        // 堆保存权值；从尚未合并的根中寻找对应编号。
        // 相同权值按编号选择，左右孩子必须是不同结点。
        int left = -1;
        int right = -1;
        for (size_t i = 0; i < _nodes.size(); ++i)
        {
            if (_nodes[i]._parent == -1 && _nodes[i]._weight == leftWeight)
            {
                left = static_cast<int>(i);
                break;
            }
        }
        for (size_t i = 0; i < _nodes.size(); ++i)
        {
            if (static_cast<int>(i) != left && _nodes[i]._parent == -1
                && _nodes[i]._weight == rightWeight)
            {
                right = static_cast<int>(i);
                break;
            }
        }

        int parent = static_cast<int>(_nodes.size());
        _nodes.push_back(Node(leftWeight + rightWeight, left, right));
        _nodes[left]._parent = parent;
        _nodes[right]._parent = parent;
        heap.HeapPush(leftWeight + rightWeight);
    }
}

void HuffmanTree::Print() const
{
    cout << "\n哈夫曼树（编号从 0 开始，-1 表示不存在）\n编号\t权值\t双亲\t左孩子\t右孩子\n";
    for (size_t i = 0; i < _nodes.size(); ++i)
    {
        const Node &node = _nodes[i];
        cout << i << '\t' << node._weight << '\t' << node._parent << '\t'
             << node._left << '\t' << node._right << '\n';
    }
    cout << "权值\t哈夫曼编码（左 0，右 1）\n";
    for (int i = 0; i < _leafCount; ++i)
    {
        string code;
        int child = i;
        while (_nodes[child]._parent != -1)
        {
            int parent = _nodes[child]._parent;
            code += _nodes[parent]._left == child ? '0' : '1';
            child = parent;
        }
        reverse(code.begin(), code.end());
        // 单结点树用 0 表示编码，树的带权路径长度仍为 0。
        if (code.empty())
        {
            code = "0";
        }
        cout << _nodes[i]._weight << '\t' << code << '\n';
    }
}

int HuffmanTree::GetWPL() const
{
    // 所有内部结点的权值之和等于各叶子“权值 × 深度”之和。
    int wpl = 0;
    for (size_t i = _leafCount; i < _nodes.size(); ++i)
    {
        if (wpl > INT_MAX - _nodes[i]._weight)
        {
            throw overflow_error("带权路径长度超出 int 范围");
        }
        wpl += _nodes[i]._weight;
    }
    return wpl;
}
