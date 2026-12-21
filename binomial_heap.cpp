#include "binomial_heap.h"

// 节点构造函数
BinomialNode::BinomialNode(int k)
    : key(k), degree(0), parent(nullptr), child(nullptr), sibling(nullptr) {}

// 堆构造函数
BinomialHeap::BinomialHeap() : minNode(nullptr) {}

// 析构函数
BinomialHeap::~BinomialHeap() {
    makeHeap();
}

// 链接两个度数相同的二项树：y做x的子树
void BinomialHeap::linkTrees(BinomialNode* y, BinomialNode* x) {
    y->parent = x;
    y->sibling = x->child;
    x->child = y;
    x->degree++;
}

// 归并两个根链表，按度数升序
list<BinomialNode*> BinomialHeap::mergeRootLists(list<BinomialNode*>& l1, list<BinomialNode*>& l2) {
    list<BinomialNode*> res;
    auto it1 = l1.begin(), it2 = l2.begin();
    while (it1 != l1.end() && it2 != l2.end()) {
        if ((*it1)->degree <= (*it2)->degree) {
            res.push_back(*it1);
            ++it1;
        } else {
            res.push_back(*it2);
            ++it2;
        }
    }
    while (it1 != l1.end()) {
        res.push_back(*it1);
        ++it1;
    }
    while (it2 != l2.end()) {
        res.push_back(*it2);
        ++it2;
    }
    return res;
}

// 递归查找节点
BinomialNode* BinomialHeap::findNodeRecursive(BinomialNode* node, int key) {
    if (!node) return nullptr;
    if (node->key == key) return node;
    BinomialNode* res = findNodeRecursive(node->child, key);
    if (res) return res;
    return findNodeRecursive(node->sibling, key);
}

// 递归释放树内存
void BinomialHeap::destroyTree(BinomialNode* node) {
    if (!node) return;
    destroyTree(node->child);
    destroyTree(node->sibling);
    delete node;
}

// 更新最小值指针
void BinomialHeap::updateMinNode() {
    minNode = nullptr;
    for (auto node : rootList) {
        if (!minNode || node->key < minNode->key) {
            minNode = node;
        }
    }
}

// 清空堆
void BinomialHeap::makeHeap() {
    for (auto root : rootList) {
        destroyTree(root);
    }
    rootList.clear();
    minNode = nullptr;
}

// 找最小值
int BinomialHeap::findMin() {
    if (isEmpty()) {
        throw runtime_error("堆为空，无最小值");
    }
    return minNode->key;
}

// ==============================================
// 核心合并函数
// ==============================================
void BinomialHeap::heapUnion(BinomialHeap& other) {
    if (other.isEmpty()) return;

    // 第一步：合并两个根链表
    rootList = mergeRootLists(rootList, other.rootList);
    other.rootList.clear();
    other.minNode = nullptr;

    if (rootList.empty()) {
        minNode = nullptr;
        return;
    }

    // 第二步：合并相同度数的树，标准双指针实现
    auto curr = rootList.begin();
    auto next = std::next(curr);

    while (next != rootList.end()) {
        // 度数不同，往后走
        if ((*curr)->degree != (*next)->degree) {
            curr = next;
            next = std::next(curr);
        } 
        // 度数相同，合并
        else {
            // 小的做父节点
            if ((*curr)->key <= (*next)->key) {
                linkTrees(*next, *curr);
                next = rootList.erase(next);
            } else {
                linkTrees(*curr, *next);
                curr = rootList.erase(curr);
                next = std::next(curr);
            }
        }
    }

    // 更新最小值
    updateMinNode();
}

// 插入元素
void BinomialHeap::insert(int key) {
    BinomialHeap temp;
    temp.rootList.push_back(new BinomialNode(key));
    temp.minNode = temp.rootList.front();
    heapUnion(temp);
}

// 提取最小值
int BinomialHeap::extractMin() {
    if (isEmpty()) {
        throw runtime_error("堆为空，无法提取最小值");
    }

    int minVal = minNode->key;
    list<BinomialNode*> children;

    // 收集最小根的所有子节点，逆序排列（度数从小到大）
    BinomialNode* child = minNode->child;
    while (child) {
        BinomialNode* next = child->sibling;
        child->parent = nullptr;
        child->sibling = nullptr;
        children.push_front(child);
        child = next;
    }

    // 删除最小根
    rootList.remove(minNode);
    delete minNode;

    // 合并子树到原堆
    BinomialHeap temp;
    temp.rootList = children;
    heapUnion(temp);

    updateMinNode();
    return minVal;
}

// 减小键值
void BinomialHeap::decreaseKey(int oldKey, int newKey) {
    if (newKey >= oldKey) {
        throw runtime_error("新键值必须小于原键值");
    }

    BinomialNode* target = nullptr;
    for (auto root : rootList) {
        target = findNodeRecursive(root, oldKey);
        if (target) break;
    }
    if (!target) {
        throw runtime_error("未找到指定键值的节点");
    }

    // 修改值并向上冒泡
    target->key = newKey;
    BinomialNode* curr = target;
    BinomialNode* parent = curr->parent;

    while (parent && curr->key < parent->key) {
        swap(curr->key, parent->key);
        curr = parent;
        parent = curr->parent;
    }

    updateMinNode();
}

// 删除节点
void BinomialHeap::deleteKey(int key) {
    decreaseKey(key, INT_MIN);
    extractMin();
}

// 判断堆是否为空
bool BinomialHeap::isEmpty() const {
    return rootList.empty();
}

// 获取根链表（可视化用）
const list<BinomialNode*>& BinomialHeap::getRootList() const {
    return rootList;
}
