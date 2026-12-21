#include "MainWindow.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setWindowTitle("二项堆可视化演示");
    setMinimumSize(1200, 800);

    // 中央控件
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // 布局
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    // 操作栏布局
    QHBoxLayout* opLayout = new QHBoxLayout();

    // 插入控件
    opLayout->addWidget(new QLabel("插入/删除值:"));
    m_keyInput = new QLineEdit(this);
    m_keyInput->setFixedWidth(80);
    opLayout->addWidget(m_keyInput);
    QPushButton* insertBtn = new QPushButton("插入", this);
    connect(insertBtn, &QPushButton::clicked, this, &MainWindow::onInsertClicked);
    opLayout->addWidget(insertBtn);

    opLayout->addSpacing(20);

    // 提取最小按钮
    QPushButton* extractBtn = new QPushButton("提取最小值", this);
    connect(extractBtn, &QPushButton::clicked, this, &MainWindow::onExtractMinClicked);
    opLayout->addWidget(extractBtn);

    opLayout->addSpacing(20);

    // 减小键值控件
    opLayout->addWidget(new QLabel("旧值:"));
    m_oldKeyInput = new QLineEdit(this);
    m_oldKeyInput->setFixedWidth(80);
    opLayout->addWidget(m_oldKeyInput);
    opLayout->addWidget(new QLabel("新值:"));
    m_newKeyInput = new QLineEdit(this);
    m_newKeyInput->setFixedWidth(80);
    opLayout->addWidget(m_newKeyInput);
    QPushButton* decreaseBtn = new QPushButton("减小键值", this);
    connect(decreaseBtn, &QPushButton::clicked, this, &MainWindow::onDecreaseKeyClicked);
    opLayout->addWidget(decreaseBtn);

    opLayout->addSpacing(20);

    // 删除按钮
    QPushButton* deleteBtn = new QPushButton("删除节点", this);
    connect(deleteBtn, &QPushButton::clicked, this, &MainWindow::onDeleteKeyClicked);
    opLayout->addWidget(deleteBtn);

    opLayout->addSpacing(20);

    // 清空按钮
    QPushButton* clearBtn = new QPushButton("清空堆", this);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    opLayout->addWidget(clearBtn);

    opLayout->addSpacing(20);

    // 合并演示按钮
    QPushButton* mergeBtn = new QPushButton("合并演示", this);
    connect(mergeBtn, &QPushButton::clicked, this, &MainWindow::onMergeDemoClicked);
    opLayout->addWidget(mergeBtn);

    opLayout->addStretch();
    mainLayout->addLayout(opLayout);

    // 绘图区
    m_heapWidget = new HeapWidget(this);
    m_heapWidget->setHeap(&m_heap);
    mainLayout->addWidget(m_heapWidget);

    // 状态栏
    statusBar()->showMessage("就绪");
}

void MainWindow::onInsertClicked() {
    bool ok;
    int key = m_keyInput->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "输入错误", "请输入有效整数");
        return;
    }
    try {
        m_heap.insert(key);
        m_heapWidget->setHeap(&m_heap);
        statusBar()->showMessage(QString("成功插入值: %1").arg(key));
        m_keyInput->clear();
    } catch (const exception& e) {
        QMessageBox::critical(this, "操作失败", e.what());
    }
}

void MainWindow::onExtractMinClicked() {
    try {
        int minVal = m_heap.extractMin();
        m_heapWidget->setHeap(&m_heap);
        statusBar()->showMessage(QString("提取最小值: %1").arg(minVal));
    } catch (const exception& e) {
        QMessageBox::critical(this, "操作失败", e.what());
    }
}

void MainWindow::onDecreaseKeyClicked() {
    bool ok1, ok2;
    int oldKey = m_oldKeyInput->text().toInt(&ok1);
    int newKey = m_newKeyInput->text().toInt(&ok2);
    if (!ok1 || !ok2) {
        QMessageBox::warning(this, "输入错误", "请输入有效整数");
        return;
    }
    try {
        m_heap.decreaseKey(oldKey, newKey);
        m_heapWidget->setHeap(&m_heap);
        statusBar()->showMessage(QString("成功将%1减小为%2").arg(oldKey).arg(newKey));
        m_oldKeyInput->clear();
        m_newKeyInput->clear();
    } catch (const exception& e) {
        QMessageBox::critical(this, "操作失败", e.what());
    }
}

void MainWindow::onDeleteKeyClicked() {
    bool ok;
    int key = m_keyInput->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "输入错误", "请输入要删除的有效整数");
        return;
    }
    try {
        m_heap.deleteKey(key);
        m_heapWidget->setHeap(&m_heap);
        statusBar()->showMessage(QString("成功删除值: %1").arg(key));
        m_keyInput->clear();
    } catch (const exception& e) {
        QMessageBox::critical(this, "操作失败", e.what());
    }
}

void MainWindow::onClearClicked() {
    m_heap.makeHeap();
    m_heapWidget->setHeap(&m_heap);
    statusBar()->showMessage("已清空二项堆");
}

void MainWindow::onMergeDemoClicked() {
    // 创建另一个堆做演示
    BinomialHeap otherHeap;
    otherHeap.insert(10);
    otherHeap.insert(20);
    otherHeap.insert(5);
    otherHeap.insert(15);
    try {
        m_heap.heapUnion(otherHeap);
        m_heapWidget->setHeap(&m_heap);
        statusBar()->showMessage("已合并演示堆（包含元素:5,10,15,20）");
    } catch (const exception& e) {
        QMessageBox::critical(this, "操作失败", e.what());
    }
}