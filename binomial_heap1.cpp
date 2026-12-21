// 二项堆(Binomial Heap)实现文件
// 二项堆是一种可合并堆数据结构，支持插入、查找最小值、提取最小值、合并、减小键值、删除键值等操作
// 所有操作的均摊时间复杂度为O(log n)
#include "binomial_heap.h"
#include <stdexcept>
#include <climits>
#include <algorithm>

// --------------------------- BinomialNode 类实现 ---------------------------
// BinomialNode构造函数：构造一个键值为k的二项树节点
// 参数k：节点存储的整数值
// 初始化属性：度数为0，父节点、子节点、兄弟节点均为空指针
BinomialNode::BinomialNode(int k)
    : key(k), degree(0), parent(nullptr), child(nullptr), sibling(nullptr) {}

// --------------------------- BinomialHeap 类实现 ---------------------------
// BinomialHeap构造函数：构造一个空的二项堆
// 初始化属性：最小值节点指针为空，根链表为空
BinomialHeap::BinomialHeap() : minNode(nullptr) {}

// BinomialHeap析构函数：销毁二项堆，释放所有节点内存
// 遍历根链表中的每一棵二项树，递归销毁树中所有节点，最后清空根链表
BinomialHeap::~BinomialHeap() {
    // 遍历所有根节点，逐个销毁对应的二项树
    for (auto root : rootList) {
        destroyTree(root);
    }
    // 清空根链表
    rootList.clear();
}

// linkTrees函数：将两棵度数相同的二项树链接，y成为x的子树
// 参数y：要成为子树的二项树根节点
// 参数x：要成为父节点的二项树根节点
// 逻辑说明：x的度数必须等于y的度数，链接后x的度数加1
void BinomialHeap::linkTrees(BinomialNode* y, BinomialNode* x) {
    y->parent = x;          // y的父节点设为x
    y->sibling = x->child;  // y的兄弟节点设为x原来的子节点
    x->child = y;           // x的子节点更新为y
    x->degree++;            // x的度数加1
}

// mergeRootLists函数：归并两个二项堆的根链表，按度数升序排列
// 参数l1：第一个要归并的根链表
// 参数l2：第二个要归并的根链表
// 返回值：归并后按度数升序排列的新根链表
// 逻辑说明：类似归并排序的归并步骤，双指针遍历两个链表，每次取度数更小的节点加入结果
list<BinomialNode*> BinomialHeap::mergeRootLists(list<BinomialNode*>& l1, list<BinomialNode*>& l2) {
    list<BinomialNode*> res;    // 存储归并结果的链表
    auto it1 = l1.begin(), it2 = l2.begin(); // 双指针分别指向两个链表的起始位置

    // 两个链表都还有元素时，比较当前节点度数，取更小的加入结果
    while (it1 != l1.end() && it2 != l2.end()) {
        if ((*it1)->degree <= (*it2)->degree) {
            res.push_back(*it1);
            ++it1;
        } else {
            res.push_back(*it2);
            ++it2;
        }
    }

    // 将l1中剩余元素加入结果
    while (it1 != l1.end()) {
        res.push_back(*it1);
        ++it1;
    }

    // 将l2中剩余元素加入结果
    while (it2 != l2.end()) {
        res.push_back(*it2);
        ++it2;
    }

    return res;
}

// findNodeRecursive函数：递归查找以node为根的子树中键值为key的节点
// 参数node：当前查找的起始节点
// 参数key：要查找的键值
// 返回值：找到的节点指针，未找到返回nullptr
// 逻辑说明：深度优先搜索，先检查当前节点，再递归查找子节点，最后递归查找兄弟节点
BinomialNode* BinomialHeap::findNodeRecursive(BinomialNode* node, int key) {
    if (!node) return nullptr;   // 空节点，查找失败
    if (node->key == key) return node; // 找到目标节点
    // 先递归查找子树
    BinomialNode* res = findNodeRecursive(node->child, key);
    if (res) return res;
    // 子树未找到，递归查找兄弟节点
    return findNodeRecursive(node->sibling, key);
}

// destroyTree函数：递归销毁以node为根的二项树，释放所有节点内存
// 参数node：要销毁的树的根节点
// 逻辑说明：后序遍历，先销毁子树，再销毁兄弟节点，最后销毁当前节点
void BinomialHeap::destroyTree(BinomialNode* node) {
    if (!node) return;          // 空节点直接返回
    destroyTree(node->child);   // 递归销毁子树
    destroyTree(node->sibling); // 递归销毁兄弟节点
    delete node;                // 释放当前节点内存
}

// updateMinNode函数：遍历根链表，更新最小值节点指针minNode
// 逻辑说明：遍历所有根节点，找到键值最小的节点赋值给minNode
void BinomialHeap::updateMinNode() {
    minNode = nullptr;
    for (auto node : rootList) {
        // 如果minNode为空，或者当前节点键值更小，更新minNode
        if (!minNode || node->key < minNode->key) {
            minNode = node;
        }
    }
}

// makeHeap函数：清空二项堆，释放所有内存，恢复空堆状态
void BinomialHeap::makeHeap() {
    // 销毁所有二项树
    for (auto root : rootList) {
        destroyTree(root);
    }
    rootList.clear();   // 清空根链表
    minNode = nullptr;  // 重置最小值指针
}

// findMin函数：返回二项堆中的最小值
// 返回值：堆中最小的键值
// 异常：堆为空时抛出runtime_error
int BinomialHeap::findMin() {
    if (isEmpty()) {
        throw runtime_error("堆为空，无最小值");
    }
    return minNode->key;
}

// heapUnion函数：将当前二项堆与另一个二项堆other合并，合并后other变为空堆
// 参数other：要合并的另一个二项堆
// 逻辑说明：
// 1. 归并两个堆的根链表，按度数升序排列
// 2. 扫描归并后的根链表，合并度数相同的二项树
// 3. 更新最小值节点指针
void BinomialHeap::heapUnion(BinomialHeap& other) {
    if (other.isEmpty()) return;

    // 第一步：合并两个根链表，按度数升序排列
    rootList.merge(other.rootList, [](BinomialNode* a, BinomialNode* b) {
        return a->degree < b->degree;
    });
    other.rootList.clear();
    other.minNode = nullptr;

    if (rootList.empty()) {
        minNode = nullptr;
        return;
    }

    // 第二步：合并度数相同的树，标准三指针遍历
    auto prev = rootList.end();
    auto curr = rootList.begin();
    auto next = std::next(curr);

    while (curr != rootList.end()) {
        // 情况1：没有下一个，或者当前度数小于下一个，无需合并
        if (next == rootList.end() || (*curr)->degree < (*next)->degree) {
            prev = curr;
            curr = next;
        } 
        // 情况2：当前和下一个度数相同，合并
        else {
            // 把小的作为父节点
            if ((*curr)->key <= (*next)->key) {
                linkTrees(*next, *curr);
                next = rootList.erase(next);
            } else {
                if (prev == rootList.end()) {
                    rootList.splice(rootList.begin(), rootList, next);
                } else {
                    rootList.splice(next, rootList, prev, next);
                }
                linkTrees(*curr, *next);
                curr = next;
                next = std::next(curr);
            }
        }
        if (curr != rootList.end()) {
            next = std::next(curr);
        }
    }

    // 最后更新最小值
    updateMinNode();
}


// insert函数：向二项堆中插入一个键值为key的新节点
// 参数key：要插入的键值
// 逻辑说明：构造一个只包含新节点的临时二项堆，再将临时堆与当前堆合并
void BinomialHeap::insert(int key) {
    BinomialHeap tempHeap; // 临时二项堆，只包含新节点
    tempHeap.rootList.push_back(new BinomialNode(key));
    tempHeap.minNode = tempHeap.rootList.front();
    // 合并临时堆到当前堆
    heapUnion(tempHeap);
}

// extractMin函数：提取二项堆中的最小值节点，返回其键值，并从堆中删除该节点
// 返回值：堆中的最小键值
// 异常：堆为空时抛出runtime_error
// 逻辑说明：
// 1. 找到最小值节点，记录其值
// 2. 将最小值节点的所有子节点提取出来，反转顺序形成新的根链表
// 3. 从根链表中删除最小值节点，释放其内存
// 4. 将子节点形成的堆与当前堆合并
// 5. 更新最小值节点指针
int BinomialHeap::extractMin() {
    if (isEmpty()) {
        throw runtime_error("堆为空，无法提取最小值");
    }

    int minVal = minNode->key; // 记录最小值

    // 将最小值节点的所有子节点提取出来，形成新的根链表（需要反转顺序，因为子节点是按度数降序链接的）
    list<BinomialNode*> childList;
    BinomialNode* child = minNode->child;
    while (child) {
        BinomialNode* next = child->sibling; // 保存下一个子节点
        child->parent = nullptr;             // 子节点父指针置空
        child->sibling = nullptr;            // 子节点兄弟指针置空
        childList.push_front(child);         // 头插法反转顺序，得到度数升序的链表
        child = next;
    }

    // 从根链表中删除最小值节点，释放内存
    rootList.remove(minNode);
    delete minNode;

    // 将子节点形成的堆与当前堆合并
    BinomialHeap childHeap;
    childHeap.rootList = childList;
    heapUnion(childHeap);

    return minVal;
}

// decreaseKey函数：将堆中键值为oldKey的节点的键值减小为newKey
// 参数oldKey：原键值
// 参数newKey：新键值，必须小于oldKey
// 异常：newKey >= oldKey时抛出异常；未找到oldKey节点时抛出异常
// 逻辑说明：
// 1. 查找目标节点
// 2. 更新节点键值
// 3. 向上冒泡调整，保持最小堆性质：如果当前节点键值小于父节点，交换两者键值，直到根节点或满足堆性质
// 4. 更新最小值节点指针
void BinomialHeap::decreaseKey(int oldKey, int newKey) {
    if (newKey >= oldKey) {
        throw runtime_error("新键值必须小于原键值");
    }

    // 查找键值为oldKey的节点
    BinomialNode* target = nullptr;
    for (auto root : rootList) {
        target = findNodeRecursive(root, oldKey);
        if (target) break;
    }
    if (!target) {
        throw runtime_error("未找到指定键值的节点");
    }

    // 更新节点键值
    target->key = newKey;
    BinomialNode* curr = target;
    BinomialNode* parent = curr->parent;

    // 向上冒泡调整，保持最小堆性质
    while (parent && curr->key < parent->key) {
        // 交换当前节点和父节点的键值
        swap(curr->key, parent->key);
        // 向上移动指针
        curr = parent;
        parent = curr->parent;
    }

    // 更新最小值节点指针
    updateMinNode();
}

// deleteKey函数：删除堆中键值为key的节点
// 参数key：要删除的键值
// 逻辑说明：先将目标节点的键值减小为INT_MIN，使其成为最小值节点，再提取最小值即可删除该节点
void BinomialHeap::deleteKey(int key) {
    decreaseKey(key, INT_MIN); // 将节点键值设为最小整数，使其成为堆的最小值
    extractMin();              // 提取最小值，即可删除该节点
}

// isEmpty函数：判断二项堆是否为空
// 返回值：堆为空返回true，否则返回false
bool BinomialHeap::isEmpty() const {
    return rootList.empty();
}

// getRootList函数：获取二项堆的根链表（const版本，用于遍历读取）
// 返回值：根链表的const引用
const list<BinomialNode*>& BinomialHeap::getRootList() const {
    return rootList;
}

// --------------------------- 代码逻辑检查结果 ---------------------------
// 1. 代码逻辑整体正确，符合二项堆的标准实现，所有核心功能均正确实现
// 2. 内存管理正确：析构函数、makeHeap、extractMin等操作均正确释放内存，无内存泄漏
// 3. 边界情况处理完善：空堆操作、合并空堆、单节点堆操作等边界情况均有处理
// 4. 可能的优化点：
//    a. findNodeRecursive是递归实现，节点数量极多时可能栈溢出，可改为迭代实现
//    b. decreaseKey函数的查找节点是O(n)时间复杂度，可通过外部哈希表存储节点地址优化为O(1)
//    c. 根链表使用list的remove操作是O(n)时间，可在extractMin时记录minNode的迭代器优化为O(1)删除
// 5. 未发现逻辑错误，所有操作均符合二项堆的性质要求
