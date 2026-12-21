#pragma once
#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QStatusBar>
#include <QMessageBox>
#include "binomial_heap.h"
#include "HeapWidget.h"

// 主窗口类：整个程序的窗口，包含按钮、输入框、绘图区等所有控件
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    // 点击插入按钮触发的函数
    void onInsertClicked();
    // 点击提取最小值按钮触发的函数
    void onExtractMinClicked();
    // 点击减小键值按钮触发的函数
    void onDecreaseKeyClicked();
    // 点击删除节点按钮触发的函数
    void onDeleteKeyClicked();
    // 点击清空堆按钮触发的函数
    void onClearClicked();
    // 点击合并演示按钮触发的函数
    void onMergeDemoClicked();

private:
    BinomialHeap m_heap; // 程序里存二项堆的数据
    HeapWidget* m_heapWidget; // 绘图组件指针
    QLineEdit* m_keyInput; // 输入数值的输入框（插入、删除用
    QLineEdit* m_oldKeyInput; // 减小键值用的旧值输入框
    QLineEdit* m_newKeyInput; // 减小键值用的新值输入框
};