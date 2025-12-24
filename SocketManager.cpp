#include "SocketManager.h"
#include <QDebug>

/**
 * @brief SocketManager 类构造函数。
 *
 * 初始化本地套接字，并连接信号槽。
 *
 * @param parent 父对象指针，默认值为 nullptr。
 */
SocketManager::SocketManager(QObject *parent) : QObject(parent)
{
    m_socket = new QLocalSocket(this);   // 创建本地套接字，父对象为当前类实例
    /* 连接信号槽 */
    connect(m_socket, &QLocalSocket::connected, this, &SocketManager::onConnected);
    connect(m_socket, &QLocalSocket::disconnected, this, &SocketManager::onDisconnected);
    connect(m_socket, &QLocalSocket::readyRead, this, &SocketManager::onReadyRead);
    /* 连接到后端服务器错误槽函数,用于处理连接错误 */
    connect(m_socket, QOverload<QLocalSocket::LocalSocketError>::of(&QLocalSocket::error),
            this, &SocketManager::onError);
}

/**
 * @brief SocketManager 类析构函数。
 *
 * 关闭本地套接字连接。
 */
SocketManager::~SocketManager()
{
    if (m_socket->isOpen()) {
        m_socket->close();
    }
}

/**
 * @brief 连接到后端服务器。
 *
 * @param path 服务器路径，默认值为 "/tmp/imx6ull_socket"。
 */
void SocketManager::connectToServer(const QString &path)
{
    m_serverPath = path;
    if (m_socket->state() != QLocalSocket::ConnectedState) {
        m_socket->connectToServer(m_serverPath);
    }
}

/**
 * @brief 发送命令到后端服务器。
 *
 * @param device 设备名称，例如 "led"。
 * @param action 操作指令，例如 "on" 或 "off"。
 */
void SocketManager::sendCommand(const QString &device, const QString &action)
{
    /* 检查套接字是否已连接 */
    if (m_socket->state() != QLocalSocket::ConnectedState) {
        qWarning() << "Socket not connected!";
        return;
    }

    /* 构造 JSON 消息 */
    QJsonObject obj;
    obj.insert("device", device);
    obj.insert("action", action);
    
    /* 序列化 JSON 对象为 JSON 字符串 */
    QByteArray body = QJsonDocument(obj).toJson(QJsonDocument::Compact);

    /* 计算长度并转为网络字节序（大端） */
    uint32_t len = static_cast<uint32_t>(body.size());
    uint32_t netLen = qToBigEndian<uint32_t>(len);

    /* 写入：头(4字节) + 体 */
    m_socket->write(reinterpret_cast<const char*>(&netLen), 4);     // 写入长度头
    m_socket->write(body);                                          // 写入 JSON 体                         
    m_socket->flush();                                              // 刷新套接字，确保数据发送
}

/**
 * @brief 读取后端服务器回传消息槽函数。
 *
 * 当后端服务器回传消息时，会触发该槽函数。
 * 它会从套接字中读取数据，并解析为 JSON 格式。
 */
void SocketManager::onReadyRead()
{
    /* 从套接字读取所有数据 */
    m_buffer.append(m_socket->readAll());

    /* 解析 JSON 消息 */
    while (m_buffer.size() >= 4) {
        uint32_t netLen;
        memcpy(&netLen, m_buffer.data(), 4);
        uint32_t payloadLen = qFromBigEndian<uint32_t>(netLen);    // 转换为主机字节序
        /* 检查是否有足够数据 */
        if (m_buffer.size() < (4 + payloadLen)) {
            break; // 数据未收全
        }

        /* 提取 JSON 体 */
        QByteArray jsonData = m_buffer.mid(4, payloadLen);  // 提取 JSON 体
        m_buffer.remove(0, 4 + payloadLen);                 // 移除已处理数据

        /* 解析 JSON 文档 */
        QJsonDocument doc = QJsonDocument::fromJson(jsonData);

        /* 检查 JSON 文档是否有效 */
        if (!doc.isNull()) {
            emit messageReceived(doc.object());
        }
    }
}

/**
 * @brief 连接到后端服务器成功槽函数。
 *
 * 当与后端服务器成功建立连接时，会触发该槽函数。
 */
void SocketManager::onConnected() { emit connectionStatusChanged(true); }

/**
 * @brief 连接到后端服务器断开槽函数。
 *
 * 当与后端服务器断开连接时，会触发该槽函数。
 */
void SocketManager::onDisconnected() { emit connectionStatusChanged(false); m_buffer.clear(); }

/**
 * @brief 连接到后端服务器错误槽函数。
 *
 * 当与后端服务器连接发生错误时，会触发该槽函数。
 *
 * @param err 套接字错误码。
 */
void SocketManager::onError(QLocalSocket::LocalSocketError err) { qCritical() << "Socket Error:" << m_socket->errorString(); }
