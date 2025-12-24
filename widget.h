#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QThread>
#include <QJsonObject>
#include "SocketManager.h" // 必须包含以便识别类型

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

signals:
    /*定义一个信号，用于跨线程发送指令*/
    void uiRequestSend(QString device, QString action);  

private:
    Ui::Widget *ui;
    SocketManager *m_socketManager;                     // 套接字管理器指针
    QThread *m_commThread;                              // 通信线程指针

private:
    /* 信号槽函数定义 */
    void onDataReceived(const QJsonObject &json);       // 接收后端服务器回传消息槽函数
    void onStatusChanged(bool connected);               // 连接状态改变槽函数
    void ledButtonClicked();                            // led按钮点击槽函数

};
#endif // WIDGET_H
