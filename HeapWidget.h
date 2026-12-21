#pragma once
#include <QWidget>
#include <QPainter>
#include "binomial_heap.h"

// 自定义绘图组件：专门用来在窗口上画二项堆的结构
class HeapWidget : public QWidget {
    Q_OBJECT
public:
    explicit HeapWidget(QWidget *parent = nullptr);
    // 给绘图组件传二项堆的指针，这样就能知道要画什么内容
    void setHeap(const BinomialHeap* heap);

protected:
    // Qt的绘图事件：每次窗口需要刷新的时候就会自动调用这个函数画图
    void paintEvent(QPaintEvent *event) override;

private:
    const BinomialHeap* m_heap; // 指向要画的二项堆
    const int NODE_RADIUS = 20;   // 每个节点圆的半径
    const int LEVEL_GAP = 60;     // 上下两层节点之间的垂直距离
    const int NODE_GAP = 30;      // 左右两个节点之间的水平距离

    // 递归画一棵二项树：从根节点node开始，在(x,y)位置画
    void drawTree(QPainter& painter, BinomialNode* node, int x, int y, int level);
    // 计算一棵二项树需要占多大宽度，方便布局
    int treeWidth(BinomialNode* node);
};