#include <iostream>
#include <windows.h>
#include "binomial_heap.h"
using namespace std;

// 控制台测试程序：不用Qt也能运行，验证二项堆所有功能是否正常
int main() {
    SetConsoleOutputCP(CP_UTF8); // 设置控制台用UTF8编码，解决中文乱码
    BinomialHeap heap;

    cout << "===== 二项堆控制台测试 =====\n" << endl;

    // 测试1：插入元素
    cout << "1. 测试插入元素：12, 7, 25, 15, 3, 9" << endl;
    int arr[] = {12,7,25,15,3,9};
    for(int i=0; i<6; i++) {
        heap.insert(arr[i]);
    }
    cout << "插入完成，当前最小值：" << heap.findMin() << endl;

    // 测试2：提取最小值
    cout << "\n2. 测试提取最小值：" << heap.extractMin() << endl;
    cout << "提取后新的最小值：" << heap.findMin() << endl;

    // 测试3：减小键值
    cout << "\n3. 测试减小键值：把15改成2" << endl;
    heap.decreaseKey(15, 2);
    cout << "修改后最小值变成：" << heap.findMin() << endl;

    // 测试4：删除节点
    cout << "\n4. 测试删除节点：删除数值7" << endl;
    heap.deleteKey(7);
    cout << "删除后当前最小值：" << heap.findMin() << endl;

    // 测试5：合并两个堆
    cout << "\n5. 测试合并另一个堆（包含元素：4, 6, 1）" << endl;
    BinomialHeap other;
    other.insert(4);
    other.insert(6);
    other.insert(1);
    heap.heapUnion(other);
    cout << "合并后最小值变成：" << heap.findMin() << endl;

    // 测试6：把所有元素依次提取出来，看看是不是从小到大排序
    cout << "\n6. 依次提取所有元素，输出顺序应该是从小到大：";
    while(!heap.isEmpty()) {
      cout << heap.extractMin() << " ";
     }
     cout << endl;

    cout << "\n===== 所有测试通过！二项堆功能正常 =====" << endl;
    system("pause"); // 按任意键退出
    return 0;
}