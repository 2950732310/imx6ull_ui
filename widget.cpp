#include "widget.h"
#include "ui_widget.h"
#include <iostream>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    
    /* 通信线程创建启动和连接套接字 */
    m_commThread = new QThread(this);                   // 通信线程
    m_socketManager = new SocketManager();              // 套接字管理器
    m_socketManager->moveToThread(m_commThread);        // 将套接字管理器移动到通信线程
    /* 跨线程信号槽连接：UI 请求发送指令 -> 套接字管理器发送指令 */
    connect(this, &Widget::uiRequestSend, m_socketManager, &SocketManager::sendCommand);     
    /* 跨线程信号槽连接：套接字管理器接收消息 -> UI 更新 */           
    connect(m_socketManager, &SocketManager::messageReceived, this, &Widget::onDataReceived);
    /* 跨线程信号槽连接：套接字管理器连接状态改变 -> UI 更新 */
    connect(m_socketManager, &SocketManager::connectionStatusChanged, this, &Widget::onStatusChanged);
    /* 跨线程信号槽连接：通信线程启动 -> 套接字管理器连接服务器 */
    connect(m_commThread, &QThread::started, m_socketManager, [this](){
        m_socketManager->connectToServer("/tmp/imx6ull_socket");
    });
    /* 启动通信线程 */
    m_commThread->start();


    /* 信号槽函数连接 */
    connect(ui->ledButton, &QtMaterialToggle::clicked, this, &Widget::ledButtonClicked);
}

Widget::~Widget()
{   
    // 安全退出线程
    m_commThread->quit();       // 退出线程事件循环
    m_commThread->wait();       // 等待线程结束
    delete m_socketManager;     // 手动删除没有父对象的 worker
    delete ui;
}


/**
 * @brief led按钮点击槽函数。
 * 当用户点击 led 按钮时，会触发该槽函数。它会根据按钮状态发送相应的指令到后端服务器。
 */
void Widget::ledButtonClicked()
{
    QString action = ui->ledButton->isChecked() ? "on" : "off";
    
    // 发射信号触发跨线程通信
    emit uiRequestSend("led", action);
    
    std::cout << "UI Request Sent: LED " << action.toStdString() << std::endl;
}

/**
 * @brief 接收后端服务器回传消息槽函数。
 * @param json 包含后端服务器回传消息的 JSON 对象。
 */
void Widget::onDataReceived(const QJsonObject &json)
{
    // 这里处理来自 i.MX6ULL 的反馈
    // if(json["device"].toString() == "led") {
    //     std::cout << "Received backend status: " << json["action"].toString().toStdString() << std::endl;
    // }
}


/**
 * @brief 当与后端服务器的连接状态改变时，会触发该槽函数。
 * @param connected 连接状态,true 表示已连接,false 表示已断开。
 */
void Widget::onStatusChanged(bool connected)
{
    // 根据连接状态禁用/启用按钮，防止离线操作
    // ui->ledButton->setEnabled(connected);
    // std::cout << "Socket Connection Status: " << (connected ? "Connected" : "Disconnected") << std::endl;
}


