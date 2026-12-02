#ifndef PACKET_H
#define PACKET_H

//Just a C++ struct to nicely define the PDUs we get from GNUradio
//For now we will not decode anything within the actual message as we assume we wouldn't know this
// could take it further so that we can see induvidual fields, this would be more towards false data injection attacks rather than simple replay

#include <QDateTime>

struct Packet
{
    quint64 id;// assigned message ID, essentially a counter of received messages
    QDateTime receivedAt;
    QByteArray rawPacket;// actual contents of the sent PDU- called packet here
};

#endif // PACKET_H
