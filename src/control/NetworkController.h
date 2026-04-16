#ifndef NETWORKCONTROLLER_H
#define NETWORKCONTROLLER_H

#include <QObject>
#include "../model/NetworkModel.h"

class NetworkController : public QObject {
    Q_OBJECT
public:
    explicit NetworkController(NetworkModel* model, QObject *parent = nullptr);

public slots:
    void handleSend(const QString& data);
    void handleConnect(const QString& protocol, const QString& ip, int port);

private:
    NetworkModel* m_model;
};

#endif // NETWORKCONTROLLER_H