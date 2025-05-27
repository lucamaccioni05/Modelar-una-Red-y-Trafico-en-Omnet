#ifndef NET
#define NET

#include <string.h>
#include <omnetpp.h>
#include <packet_m.h>

using namespace omnetpp;

class Net: public cSimpleModule {
private:

public:
    Net();
    virtual ~Net();
protected:
    virtual void initialize();
    virtual void finish();
    virtual void handleMessage(cMessage *msg);
};

Define_Module(Net);

#endif /* NET */

Net::Net() {
}

Net::~Net() {
}

void Net::initialize() {
    Packet *helloPkt = new Packet("HelloPkt", this->getParentModule()->getIndex());
    helloPkt->setSource(this->getParentModule()->getIndex());
    helloPkt->setDestination(this->getParentModule()->getIndex());
    helloPkt->setKind(2);
    helloPkt->setByteLength(80);//esto puede variar dependiendo del tamano de la red
    send(helloPkt, "toLnk$o", 0); // mandandolo clockwise por el Lnk[0]
}

void Net::finish() {
}

void Net::handleMessage(cMessage *msg) {
    Packet *pkt = (Packet *) msg;

    if(msg->getKind()==2){
        if(pkt->getDestination()!=this->getParentModule()->getIndex()){
            pkt->distancia.push_back(this->getParentModule()->getIndex());
        }else{
            
        }
    }
    
    
    
    // All msg (events) on net are packets
    // If this node is the final destination, send to App
    if (pkt->getDestination() == this->getParentModule()->getIndex()) {
        send(msg, "toApp$o");
    // If not, forward the packet to some else... to who?
    } else{
        send(msg, "toLnk$o", 0);
        }
   }

