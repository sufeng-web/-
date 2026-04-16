#include "widget.h"
#include<QTcpServer>
#include<QHostAddress>
#include <qnetworkinterface.h>
#include <QMessageBox>
#include <QDateTime>

#if defined(_MSC_VER) && (_MSC_VER >= 1600)
# pragma execution_character_set("utf-8")
#endif

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setui();
   /*setconnect();
    btnmax->setIcon(QIcon(":/res/max.png"));
    btnmin->setIcon(QIcon(":/res/mining.png"));
    btnclose->setIcon(QIcon(":/res/x.png"));
    this->setWindowFlags(Qt::FramelessWindowHint|Qt::WindowMinMaxButtonsHint);

    //this->setWindowTitle("刘某人的Server");

    typesl = Widget::TCPServer;//默认为服务器

    btnlisten->setEnabled(true);
    btnstoplisten->setEnabled(false);
    btnlineout->setEnabled(false);
    textEditRev->isReadOnly();
    //labelclient->setHidden(true);
    comboBoxClients->setHidden(true);
    //获取本地的ip
    QList<QHostAddress> addresss = QNetworkInterface::allAddresses();
    //只显示ipv4
    for(QHostAddress tmp:addresss)
    {
        if(tmp.protocol() == QAbstractSocket::IPv4Protocol)
        {
            comboBoxAddres->addItem(tmp.toString());
        }
    }*/



}

Widget::~Widget()
{
    //delete tcpserver;
    tcpclient->deleteLater();
    QList<QTcpSocket*> list = tcpserver->findChildren<QTcpSocket *>();
    for(QTcpSocket* tmp : list)
    {
        tmp->deleteLater();
    }
    if(tcpserver != nullptr)
         tcpserver->deleteLater();

    qDebug() << "Widget destructor called. Object safely destroyed.";
}
//槽函数----有新的链接 进入
void Widget::onNewConnect()
{
    if(typesl == Widget::TCPServer&&tcpserver->hasPendingConnections())
    {

        qDebug()<<"listen is connect";
        QTcpSocket* connct1 = tcpserver->nextPendingConnection();
        qDebug()<<"connect client address:"<<connct1->peerAddress().toString();
        qDebug()<<"port:"<<connct1->peerPort();
        qDebug()<<"Name:"<<connct1->peerName();
        QString info = QString("connect client address:%1\n"
                               "port:%2\n"
                               "Name:%3\n"
                               "time:%4\n"
                               "时间:%5\n"
                               "--------------\n")
                           .arg(connct1->peerAddress().toString())
                           .arg(connct1->peerPort())
                           .arg(connct1->peerName())
                           .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"))
                           .arg(QDateTime::currentDateTime().toString("yyyy年MM月dd日  hh-mm-ss"));

        // ->textEditRev->insertPlainText("connect client address:"+connct1->peerAddress().toString()+
        //                                  "port:"+QString::number(connct1->peerPort())+
        //                                  "\nName:" + connct1->peerName());
        textEditRev->insertPlainText(info);

        connect(connct1,&QTcpSocket::readyRead,this,&Widget::read);
        connect(connct1,&QTcpSocket::disconnected,this,&Widget::disnect);
        clients.push_back(connct1);

        comboBoxClients->addItem(connct1->peerAddress().toString());

    }
    if(typesl == Widget::TCPClient )
    {
        QString info = QString("connect server \n [%1 port:%2  address :%3]")
        .arg(QDateTime::currentDateTime().toString("yyyy:MM:dd hh-mm-ss"))
            .arg(tcpclient->peerAddress().toString())
            .arg(tcpclient->peerPort());
        textEditRev->append(info);
    }

}
//开始连接
void Widget::onbtnlistenclicked()
{
    updateinfo();
    if(typesl==Widget::TCPServer)
    {
        btnlisten->setText("begin listen");
        //获取端口
        tcpserver  = new QTcpServer(this);
        int port = QString(lineEditPort->text()).toInt();

        QString str = comboBoxAddres->currentText();


        QHostAddress address(str);
        //监听失败
        if(!tcpserver->listen(address,port))
        {
            qDebug()<<"listen error;";
            QMessageBox msgBox;
            msgBox.setWindowTitle("connect error");
            msgBox.setText("port busy;");
            msgBox.exec();
            return;
        }
        comboBoxServer->setEnabled(false);
        comboBoxAddres->setEnabled(false);
        textEditRev->insertPlainText("listening....\n");
        btnlineout->setEnabled(true);
        btnlisten->setEnabled(false);
        btnstoplisten->setEnabled(true);
        //labelclient->setHidden(false);
        comboBoxClients->setHidden(false);
        connect(tcpserver,SIGNAL(newConnection()),this,SLOT(onNewConnect()));
    }
    if(typesl == Widget::TCPClient)
    {
        tcpclient = new QTcpSocket;
        btnlisten->setText("连接");
        int port = QString(lineEditPort->text()).toInt();

        QString str = comboBoxAddres->currentText();

        QHostAddress address(str);
        //开始连接
        tcpclient->connectToHost(address,port);

        comboBoxServer->setEnabled(false);
        comboBoxAddres->setEnabled(false);
        textEditRev->insertPlainText("listening....\n");
        btnlineout->setEnabled(true);
        btnlisten->setEnabled(false);
        btnstoplisten->setEnabled(true);
        connect(tcpclient,SIGNAL(connected()),this,SLOT(onNewConnect()));
        connect(tcpclient,SIGNAL(readyRead()),this,SLOT(read()));
        connect(tcpclient,SIGNAL(disconnected()),this,SLOT(disnect()));
    }
}

//停止监听
void Widget::onbtnstoplistenclicked()
{
    if(typesl==Widget::TCPServer)
    {
        tcpserver->close();
        textEditRev->insertPlainText("listen closed..\n");
        btnlisten->setEnabled(true);
        btnlineout->setEnabled(false);
        btnstoplisten->setEnabled(false);
        comboBoxServer->setEnabled(true);
        comboBoxAddres->setEnabled(true);
        //labelclient->setHidden(true);
        comboBoxClients->setHidden(true);
    }
    /* 断开连接*/
    if(typesl == Widget::TCPClient)
    {
        tcpclient->disconnectFromHost();


        btnlisten->setEnabled(true);
        btnlineout->setEnabled(false);
        btnstoplisten->setEnabled(false);
        comboBoxServer->setEnabled(true);
        comboBoxAddres->setEnabled(true);

    }


}
//槽函数 当有新的数据从客户端传过来 输出到textrev
void Widget::read()
{
    if(typesl==Widget::TCPServer)
    {
        QTcpSocket* tmpSock = qobject_cast<QTcpSocket *>(sender());
        QByteArray byteall = tmpSock->readAll();
        QString info = QString("[add : %1 , port :%2 %3]\n")
                           .arg(tmpSock->peerAddress().toString())
                           .arg(tmpSock->peerPort())
                           .arg(QDateTime::currentDateTime().toString("yyyy:MM:dd hh-mm-ss"));

        textEditRev->insertPlainText(info);
        textEditRev->insertPlainText(byteall+"\n");
        //tmpSock->deleteLater();
    }
    if(typesl == Widget::TCPClient)
    {
        QByteArray beall = tcpclient->readAll();
        QString info = QString("[add : %1 , port :%2 %3]\n")
                           .arg(tcpclient->peerAddress().toString())
                           .arg(tcpclient->peerPort())
                           .arg(QDateTime::currentDateTime().toString("yyyy:MM:dd hh-mm-ss"));
        textEditRev->insertPlainText(info);
        textEditRev->insertPlainText(beall+"\n");
    }
}

//按下发送信息
void Widget::onbtnSendclicked()
{
    //QList<QTcpSocket*> tcpSocketcliens = tcpserver->findChildren<QTcpSocket*>();
    if(typesl==Widget::TCPServer)
    {
        if(comboBoxClients->currentText() == "") return ;

        QString str = comboBoxClients->currentText();
        int index  = -1;
        for(int i = 0; i < clients.count();i++)
        {
            if(str == clients[i]->peerAddress().toString())
            {
                index = i;
                break;
            }
        }
        QTcpSocket* tmpclient = clients[index];

        QString data = textEditSend->toPlainText();
        textEditRev->append(QString("[hostloacl %1]").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")));
        textEditRev->append(data);
        tmpclient->write(data.toStdString().c_str());
    }
    if(typesl==Widget::TCPClient)
    {
        QString info = textEditSend->toPlainText();
        textEditRev->append(QString("[hostlocal %1]").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")));
        textEditRev->append(info);
        QByteArray str = info.toUtf8();
        tcpclient->write(str);
    }

}

void Widget::disnect()
{
    if(typesl==Widget::TCPServer)
    {
        QTcpSocket* tmp = qobject_cast<QTcpSocket *>(sender());
        textEditRev->insertPlainText(QDateTime::currentDateTime().toString("[yyyy-MM-dd hh:mm:ss]"));
        textEditRev->insertPlainText("conenct stopped.....\n");
        clients.removeOne(tmp);
        //展示
        int index = -1 ;
        for(int i = 0; i <comboBoxClients->count();i++)
        {
            if(tmp->peerAddress().toString() == comboBoxClients->itemText(i))
            {
                index = i;
                comboBoxClients->removeItem(index);
                break;
            }

        }
        if(index == -1) qDebug()<<"discont index =  -1  错误\n";
    }
    if(typesl == Widget::TCPClient)
    {
        textEditRev->append("connect stopped!!");
    }

}

void Widget::updateinfo()
{
    QString str = comboBoxServer->currentText();
    if(str.toStdString() == "TCPClient")
    {
        typesl = Widget::TCPClient;
        return;
    }
    if(str.toStdString() == "UDP")
    {
        typesl = Widget::UDP;
        return;
    }
    if(str.toStdString() == "TCPServer")
    {
        typesl = Widget::TCPServer;
        return;
    }
}

void Widget::closeEvent(QCloseEvent *enevt)
{
    //delete tcpserver;
    QString dlgTitle = "message kuang";
    QString text = "sure exit";
    QMessageBox::StandardButton mag = QMessageBox::question(this,dlgTitle,text,QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);
    if(mag == QMessageBox::Yes)
    {
        enevt->accept();

    }
    if((mag == QMessageBox::No )||( mag == QMessageBox::Cancel))
    {
        enevt->ignore();
        return ;
    }

    if(tcpclient != nullptr)
    {
        tcpclient->deleteLater();
        QList<QTcpSocket*> list = tcpserver->findChildren<QTcpSocket *>();
        for(QTcpSocket *tmp : list)
        {
            tmp->deleteLater();
        }
    }
    if(tcpclient!=nullptr)
    {
        tcpserver->deleteLater();
    }



    qDebug() << "Widget destructor called. Object safely destroyed.";
    QWidget::closeEvent(enevt);//继续父类逻辑

}

void Widget::mousePressEvent(QMouseEvent *event)
{
    if(event->button() ==Qt::LeftButton)
    {
        lastMousePosition = event->globalPos() - this->pos();
        qDebug()<<(QString::asprintf("(x,y) = (%d,%d)",lastMousePosition.x(),lastMousePosition.y()));
    }
    QWidget::mousePressEvent(event);
}

void Widget::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons()&Qt::LeftButton)
    {
        
        QPoint mb = event->globalPos() - lastMousePosition;
        this->move(mb);
        qDebug()<<QString::asprintf("move--(%d,%d)",mb.x(),mb.y());

    }

    //QWidget::mouseMoveEvent(event);
}

void Widget::setconnect()
{
    connect(btnmax,&QPushButton::clicked,this,&Widget::onbtnmaxclicked);
    connect(btnmin,&QPushButton::clicked,this,&Widget::onbtnminclicked);
    connect(btnclose,&QPushButton::clicked,this,&Widget::onbtncloseclicked);
    connect(btncleardown,&QPushButton::clicked,this,&Widget::onbtncleardownclicked);
    connect(btnclearup,&QPushButton::clicked,this,&Widget::onbtnclearupclicked);
    connect(btnSend,&QPushButton::clicked,this,&Widget::onbtnSendclicked);
    connect(btnstoplisten,&QPushButton::clicked,this,&Widget::onbtnstoplistenclicked);
    connect(btnlisten,&QPushButton::clicked,this,&Widget::onbtnlistenclicked);

}



void Widget::onbtncleardownclicked()
{
    textEditSend->clear();
}


void Widget::onbtnclearupclicked()
{
    textEditRev->clear();
}


void Widget::onbtnminclicked()
{
    this->showMinimized();
}


void Widget::onbtnmaxclicked()
{
    if(this->isMaximized())
    {
        this->showNormal();
        btnmax->setIcon(QIcon(":/res/max.png"));
    }
    else
    {
        this->showMaximized();
        btnmax->setIcon(QIcon(":/res/min.png"));
    }

}


void Widget::onbtncloseclicked()
{
    this->close();
}



void Widget::setui()
{
    //1.左边窗口---服务选择按钮 本地主机按钮 本地端口 和 portline
    leftWidget = new QWidget(this);
    labelServer = new QLabel("@协议类型",leftWidget);
    comboBoxServer = new QComboBox(leftWidget);
    labelLocalAdd = new QLabel("@本地主机地址",leftWidget);
    comboBoxAddres = new QComboBox(leftWidget);
    labelPort = new QLabel("@本地主机端口",leftWidget);
    lineEditPort = new QLineEdit("8888",leftWidget);
    leftVlay = new QVBoxLayout(this);
    leftVlay->setContentsMargins(0,0,0,0);
    leftVlay->setSpacing(0);
    leftVlay->addWidget(labelServer);
    leftVlay->addWidget(comboBoxServer);
    leftVlay->addWidget(labelLocalAdd);
    leftVlay->addWidget(comboBoxAddres);
    leftVlay->addWidget(labelPort);
    leftVlay->addWidget(lineEditPort);

    //2.右边窗口----两个textedit 和 清除按钮  发送按钮
    rightWidget = new QWidget(this);

}

