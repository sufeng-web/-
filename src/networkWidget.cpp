#include "networkWidget.h"
#include "model/NetworkModel.h"
#include "control/NetworkController.h"

#if defined(_MSC_VER) && (_MSC_VER >= 1600)
# pragma execution_character_set("utf-8")
#endif

networkWidget::networkWidget(QWidget *parent)
	: QWidget(parent)
{
    m_model = new NetworkModel(this);
    m_controller = new NetworkController(m_model, this);

    setupUi();

    // MV connections
    connect(m_model, &NetworkModel::dataReceived, this, [this](const QString& data) {
        textReceive->append(data);
    });
}

networkWidget::~networkWidget()
{
}

void networkWidget::setupUi() {
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    QVBoxLayout *leftLayout = new QVBoxLayout();
    QVBoxLayout *rightLayout = new QVBoxLayout();

    // Left Panel - Config
    QGroupBox *groupNetConfig = new QGroupBox("网络设置");
    QVBoxLayout *netConfigLayout = new QVBoxLayout();
    comboProtocol = new QComboBox();
    comboProtocol->addItems({"UDP", "TCP Server", "TCP Client"});
    editLocalIp = new QLineEdit("127.0.0.1");
    editLocalPort = new QLineEdit("8080");
    btnConnect = new QPushButton("连接");
    
    netConfigLayout->addWidget(new QLabel("(1) 协议类型"));
    netConfigLayout->addWidget(comboProtocol);
    netConfigLayout->addWidget(new QLabel("(2) 本地IP地址"));
    netConfigLayout->addWidget(editLocalIp);
    netConfigLayout->addWidget(new QLabel("(3) 本地端口号"));
    netConfigLayout->addWidget(editLocalPort);
    netConfigLayout->addWidget(btnConnect);
    groupNetConfig->setLayout(netConfigLayout);

    // Placeholder for other configs (Receive settings, Send settings)
    QGroupBox *groupRecvConfig = new QGroupBox("接收区设置");
    QVBoxLayout *recvConfigLayout = new QVBoxLayout();
    recvConfigLayout->addWidget(new QCheckBox("十六进制显示"));
    groupRecvConfig->setLayout(recvConfigLayout);

    QGroupBox *groupSendConfig = new QGroupBox("发送区设置");
    QVBoxLayout *sendConfigLayout = new QVBoxLayout();
    sendConfigLayout->addWidget(new QCheckBox("自动发送附加位"));
    groupSendConfig->setLayout(sendConfigLayout);

    leftLayout->addWidget(groupNetConfig);
    leftLayout->addWidget(groupRecvConfig);
    leftLayout->addWidget(groupSendConfig);
    leftLayout->addStretch();

    // Right Panel - Display
    QGroupBox *groupDataRecv = new QGroupBox("网络数据接收");
    QVBoxLayout *dataRecvLayout = new QVBoxLayout();
    textReceive = new QTextEdit();
    textReceive->setReadOnly(true);
    dataRecvLayout->addWidget(textReceive);
    groupDataRecv->setLayout(dataRecvLayout);

    QHBoxLayout *sendAreaLayout = new QHBoxLayout();
    textSend = new QTextEdit();
    textSend->setMaximumHeight(100);
    btnSend = new QPushButton("发送");
    btnSend->setMaximumHeight(100);
    sendAreaLayout->addWidget(textSend);
    sendAreaLayout->addWidget(btnSend);

    rightLayout->addWidget(groupDataRecv);
    rightLayout->addLayout(sendAreaLayout);

    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(rightLayout);
    
    // Set minimal window size
    this->resize(800, 600);
    this->setWindowTitle("网络调试助手 - MVC");

    // UI actions to Controller
    connect(btnConnect, &QPushButton::clicked, this, [this]() {
        m_controller->handleConnect(comboProtocol->currentText(), editLocalIp->text(), editLocalPort->text().toInt());
    });
    connect(btnSend, &QPushButton::clicked, this, [this]() {
        m_controller->handleSend(textSend->toPlainText());
    });
}
