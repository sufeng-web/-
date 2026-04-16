#ifndef __WIDGET_H_
#define __WIDGET_H_

#include <QWidget>
#include<QTcpServer>
#include<QTcpSocket>
#include <QUdpSocket>
#include<QMouseEvent>
#include<QPushButton>
#include<QTextEdit>
#include<QComboBox>
#include<QLabel>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QLineEdit>
QT_BEGIN_NAMESPACE

QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT
    enum typeconnct{
        TCPClient,UDP,TCPServer
    };

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void setui();
private:
    QHBoxLayout* leftHlay;

    QVBoxLayout* leftVlay;
    QVBoxLayout* rigthVlay;
    QWidget* leftWidget;
    QWidget* rightWidget;
    //界面ui
private:
    QPushButton* btnmax;//最大化按钮
    QPushButton* btnmin;//最小化按钮
    QPushButton* btnclose;//关闭按钮

    QPushButton* btnlisten;//开始监听/开始链接按钮
    QPushButton* btnstoplisten; //停止监听  /停止链接
    QPushButton* btnlineout; //关闭按钮
    QPushButton* btncleardown;// 清空下窗口
    QPushButton* btnclearup;//清空上窗口
    QPushButton* btnSend; //发送信息按钮

    QTextEdit* textEditRev;//接受信息编辑框
    QTextEdit* textEditSend;//发送信息编辑框
    QLineEdit* lineEditPort;//端口框

    QLabel* labelLocalAdd;//本地主机地址标签
    QLabel* labelServer;//协议类型标签
   // QLabel* labelClient;//协议类型标签
    QLabel* labelPort;//本地主机端口标签
    QComboBox* comboBoxClients;//当是服务器端时，这个显示为已连接的客户信息
    QComboBox* comboBoxAddres;//显示有关的地址
    QComboBox* comboBoxServer;//选择服务类型：server client tcp udp

public:
    QTcpServer* tcpserver = nullptr;
    QTcpSocket* tcpclient = nullptr;
    QUdpSocket* udpclient;
    typeconnct typesl;
private:
    QVector<QTcpSocket*> clients;
private slots:
    void onNewConnect();//处理新连接
    void onbtnlistenclicked();//开始监听
    void onbtnstoplistenclicked();//停止监听
    void read();//读函数
    void onbtnSendclicked();//发送按钮;
    void disnect();//断开连接
    void onbtncleardownclicked();

    void onbtnclearupclicked();

    void onbtnminclicked();

    void onbtnmaxclicked();

    void onbtncloseclicked();

private :
    void updateinfo();//更新函数，使用tcp还是udp的更新
    void closeEvent(QCloseEvent* enevt) override;
    virtual void mousePressEvent(QMouseEvent* event) override;
    virtual void mouseMoveEvent(QMouseEvent* event) override;
    QPoint lastMousePosition;

private:
    void setconnect();
};
#endif // WIDGET_H
