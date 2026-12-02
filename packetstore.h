#ifndef PACKETSTORE_H
#define PACKETSTORE_H

//Object to store all of the received packets.
//For now will keep appending
//May implement maximum size and then FIFO behaviour

#include <QObject>

class PacketStore : public QObject
{
    Q_OBJECT
public:
    explicit PacketStore(QObject *parent = nullptr);

signals:
};

#endif // PACKETSTORE_H
