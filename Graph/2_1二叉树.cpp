#include "Heap.hpp"

using namespace std;

int ReadChoice()
{
    cout << "请输入整数：";
    int choice;
    cin >> choice;
    return choice;
}

int main()
{
    BTreeNode *root = nullptr;
    BTreeNode *copy = nullptr;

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

    return 0;
}