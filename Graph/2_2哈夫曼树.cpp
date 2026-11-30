#include "Heap.hpp"

using namespace std;

int main()
{
    const int weights[] = {7, 19, 2, 6, 32, 3, 21, 10};
    HuffmanTree tree(weights, sizeof(weights) / sizeof(weights[0]));
    tree.Print();
    cout << "带权路径长度 WPL：" << tree.GetWPL() << endl;
    return 0;
}
