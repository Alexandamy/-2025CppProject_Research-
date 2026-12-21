#include "HeapWidget.h"

// 构造函数：初始化绘图组件
HeapWidget::HeapWidget(QWidget *parent)
    : QWidget(parent), m_heap(nullptr) {}

// 设置要绘制的二项堆，设置完自动刷新画面
void HeapWidget::setHeap(const BinomialHeap* heap) {
    m_heap = heap;
    update(); // 通知Qt重新绘图
}

// 计算一棵二项树需要的总宽度：度数为k的二项树宽度是2^k*(节点大小+间距)
int HeapWidget::treeWidth(BinomialNode* node) {
    if (!node) return 0;
    // 二项树Bk宽度 = 2^k * (节点直径 + 间距)
    int nodeSize = NODE_RADIUS * 2 + NODE_GAP;
    return (1 << node->degree) * nodeSize;
}

// 递归画一棵二项树：当前节点在(x,y)位置
void HeapWidget::drawTree(QPainter& painter, BinomialNode* node, int x, int y, int level) {
    if (!node) return;

    // 先画当前节点：白色圆，里面写数值
    painter.setBrush(Qt::white);
    painter.setPen(Qt::black);
    painter.drawEllipse(x - NODE_RADIUS, y - NODE_RADIUS, NODE_RADIUS*2, NODE_RADIUS*2);
    painter.drawText(QRect(x - NODE_RADIUS, y - NODE_RADIUS, NODE_RADIUS*2, NODE_RADIUS*2),
                     Qt::AlignCenter, QString::number(node->key));

    // 绘制所有子节点：Bk有k个子节点，按度数从大到小排列，依次从左到右分配空间
    BinomialNode* child = node->child;
    int childY = y + LEVEL_GAP; // 子节点层的Y坐标
    int totalWidth = treeWidth(node); // 当前树总宽度
    int startX = x - totalWidth / 2; // 最左侧子树的起始X坐标
    int currentX = startX; // 记录当前子树要放的X位置

    while (child) {
        int childWidth = treeWidth(child);
        int childX = currentX + childWidth / 2; // 子树中心X坐标
        // 画父子节点连线
        painter.drawLine(x, y + NODE_RADIUS, childX, childY - NODE_RADIUS);
        // 递归绘制子树
        drawTree(painter, child, childX, childY, level + 1);
        // 下一个子树往右边挪
        currentX += childWidth;
        child = child->sibling;
    }
}

// 绘图事件：整个窗口要画什么都在这里写
void HeapWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing); // 让线条更平滑

    // 如果堆是空的，就在中间显示提示
    if (!m_heap || m_heap->isEmpty()) {
        painter.drawText(rect(), Qt::AlignCenter, "二项堆为空");
        return;
    }

    // 从左到右画所有的二项树，每棵树之间留80像素间距
    int startX = 50;
    int startY = 60;
    for (auto root : m_heap->getRootList()) {
        int width = treeWidth(root);
        drawTree(painter, root, startX + width/2, startY, 0);
        startX += width + 80; // 下一棵树往右边挪
    }
}