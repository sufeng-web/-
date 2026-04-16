#ifndef NETWORKMODEL_H
#define NETWORKMODEL_H

#include <QObject>

class NetworkModel : public QObject {
    Q_OBJECT
public:
    explicit NetworkModel(QObject *parent = nullptr);

signals:
    void dataReceived(const QString& data);

public slots:
    void sendData(const QString& data);
    void connectToRemote(const QString& protocol, const QString& ip, int port);
    void disconnectRemote();
};

#endif // NETWORKMODEL_H