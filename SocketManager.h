#ifndef SOCKETMANAGER_H
#define SOCKETMANAGER_H

#include <QObject>  
#include <QLocalSocket>     // 包含本地套接字类，用于与后端通信
#include <QJsonObject>      // 包含 JSON 对象类，用于构建 JSON 消息
#include <QJsonDocument>    // 包含 JSON 文档类，用于序列化 JSON 对象
#include <QtEndian>         // 包含 Qt 端ian 类，用于处理字节序转换
/**
 * @brief SocketManager 类用于管理与后端的本地套接字通信。
 *
 * 该类负责连接到后端服务器、发送命令和接收服务器回传的消息。
 * 它使用 QLocalSocket 来实现与后端的通信。
 */
class SocketManager : public QObject
{
    Q_OBJECT       /**< 声明为 QObject 类，用于信号槽机制 */
public:
    explicit SocketManager(QObject *parent = nullptr); 
    ~SocketManager();

    /**
     * @brief 连接到后端服务器。
     *
     * @param path 服务器路径，默认值为 "/tmp/imx6ull_socket"。
     */
    void connectToServer(const QString &path = "/tmp/imx6ull_socket");
    /**
     * @brief 发送命令到后端服务器。
     *
     * @param device 设备名称，例如 "led"。
     * @param action 操作指令，例如 "on" 或 "off"。
     */
    void sendCommand(const QString &device, const QString &action);

signals:
    /**
     * @brief 连接状态改变信号。
     *
     * 当与后端服务器的连接状态改变时，会触发该信号。
     *
     * @param connected 连接状态，true 表示已连接，false 表示已断开。
     */
    void connectionStatusChanged(bool connected);
    /**
     * @brief 接收后端回传消息信号。
     *
     * 当后端服务器回传消息时，会触发该信号。
     *
     * @param data 后端回传的 JSON 数据。
     */ 
    void messageReceived(const QJsonObject &data); // 用于接收后端回传

private slots:
    /**
     * @brief 读取后端服务器回传消息槽函数。
     *
     * 当后端服务器回传消息时，会触发该槽函数。
     * 它会从套接字中读取数据，并解析为 JSON 格式。
     */
    void onReadyRead();
    /**
     * @brief 连接到后端服务器成功槽函数。
     *
     * 当与后端服务器成功建立连接时，会触发该槽函数。
     */
    void onConnected();
    /**
     * @brief 连接到后端服务器断开槽函数。
     *
     * 当与后端服务器断开连接时，会触发该槽函数。
     */
    void onDisconnected();
    /**
     * @brief 连接到后端服务器错误槽函数。
     *
     * 当与后端服务器连接发生错误时，会触发该槽函数。
     *
     * @param socketError 套接字错误码。
     */
    void onError(QLocalSocket::LocalSocketError socketError);

private:
    QLocalSocket *m_socket;             // 本地套接字，用于与后端通信
    QString m_serverPath;               // 后端服务器路径
    QByteArray m_buffer;                // 接收缓冲区，处理粘包问题
};

#endif // SOCKETMANAGER_H
