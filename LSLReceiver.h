#ifndef LSLRECEIVER_H
#define LSLRECEIVER_H

#include <QThread>
#include <QVector>
#include <QString>

class LSLReceiver : public QThread {
    Q_OBJECT
public:
    void run() override;

signals:
    void newDataReceived(const QVector<float>& eegData);
    void statusUpdate(const QString& statusMsg);
};

#endif // LSLRECEIVER_H