#pragma once
#include <iostream>
#include <list>
#include <climits>
#include <algorithm>
#include <stdexcept>
using namespace std;

// 二项树节点结构体：每个节点存一个数值和各种指针
struct BinomialNode {
    int key;          // 节点存的数值
    int degree;       // 节点的度数：有几个直接子节点
    BinomialNode* parent;   // 指向父节点的指针（爹是谁）
    BinomialNode* child;    // 指向最左边第一个子节点的指针
    BinomialNode* sibling;  // 指向右边相邻兄弟节点的指针

    // 构造函数：新建节点的时候直接给数值，用explicit防止隐式类型转换
    explicit BinomialNode(int k);
};

// 二项堆类：把很多二项树合在一起管理，对外提供各种操作
class BinomialHeap {
private:
    list<BinomialNode*> rootList;  // 根链表：存所有二项树的根节点，按度数从小到大排
    BinomialNode* minNode;         // 专门指向数值最小的根节点，找最小值的时候直接拿

    // ========== 内部辅助函数：外面用不到，内部自己用 ==========
    // 链接两棵度数相同的二项树：把y接到x下面当x的最左孩子
    void linkTrees(BinomialNode* y, BinomialNode* x);

    // 把两个根链表合并成一个，还是按度数从小到大排，这里不处理度数相同的情况，只是单纯合并两个链表，用归并排序
    list<BinomialNode*> mergeRootLists(list<BinomialNode*>& l1, list<BinomialNode*>& l2);

    // 递归找指定数值的节点：从node开始往下找有没有值等于key的节点
    BinomialNode* findNodeRecursive(BinomialNode* node, int key);

    // 递归释放整棵树的内存：防止内存泄漏
    void destroyTree(BinomialNode* node);

    // 更新最小节点指针：每次堆结构变了都要重新找最小的根
    void updateMinNode();

public:
    // 构造函数：新建一个空的二项堆
    BinomialHeap();

    // 析构函数：销毁堆的时候自动释放所有节点内存
    ~BinomialHeap();

    // 1. 清空整个堆，变成空堆
    void makeHeap();

    // 2. 找堆里最小的数值
    int findMin();

    // 3. 把另一个二项堆合并到当前堆里
    void heapUnion(BinomialHeap& other);

    // 4. 往堆里插入一个新数值
    void insert(int key);

    // 5. 把最小的数值拿出来并删掉
    int extractMin();

    // 6. 把数值等于oldKey的节点，改成更小的newKey
    void decreaseKey(int oldKey, int newKey);

    // 7. 删除数值等于key的节点
    void deleteKey(int key);

    // 判断堆是不是空的
    bool isEmpty() const;

    // 获取根链表：给可视化绘图用的，能拿到所有二项树的根
    const list<BinomialNode*>& getRootList() const;
};