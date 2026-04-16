#pragma once

#include <QWidget>
#include <QPushButton>
#include <QComboBox>
#include <QLineEdit>
#include <QTextEdit>
#include <QCheckBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>

class NetworkModel;
class NetworkController;

class networkWidget : public QWidget
{
	Q_OBJECT

public:
	networkWidget(QWidget *parent = nullptr);
	~networkWidget();

private:
	void setupUi();

    // UI Elements
    QComboBox* comboProtocol;
    QLineEdit* editLocalIp;
    QLineEdit* editLocalPort;
    QPushButton* btnConnect;
    
    QTextEdit* textReceive;
    QTextEdit* textSend;
    QPushButton* btnSend;

    // MVC
    NetworkModel* m_model;
    NetworkController* m_controller;
};
