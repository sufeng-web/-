#include "NetworkController.h"
#include "../model/NetworkModel.h"

NetworkController::NetworkController(NetworkModel* model, QObject *parent)
    : QObject(parent), m_model(model) {
}

void NetworkController::handleSend(const QString& data) {
    if (m_model) {
        m_model->sendData(data);
    }
}

void NetworkController::handleConnect(const QString& protocol, const QString& ip, int port) {
    if (m_model) {
        m_model->connectToRemote(protocol, ip, port);
    }
}