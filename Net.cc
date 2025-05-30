#ifndef NET
#define NET

#include <string.h>
#include <omnetpp.h>
#include <packet_m.h>
#include <iostream>


using namespace omnetpp;

class Net: public cSimpleModule {
private:
    int nodeCount {0};
    int routingVector[300];
    bool arrived = false;
    int nodes={0};

    virtual void getRoutingVector(Packet *pkt);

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
    helloPkt->setKind(11);
    helloPkt->setByteLength(0);//esto puede variar dependiendo del tamano de la red
    helloPkt->setHopCount(0);
    for(int i=0; i<300; i++){
        helloPkt->setArray(i, -1);
        routingVector[i]=-1;
    }
    send(helloPkt, "toLnk$o", 0); // mandandolo clockwise por el Lnk[0]
}

void Net::finish() {
}

void Net::getRoutingVector(Packet *pkt){
    int i=0;
    while(pkt->getArray(i)!=-1 && i<299){
        routingVector[i]=pkt->getArray(i);
        i++;
    }
    nodes = i+1;
}

void Net::handleMessage(cMessage *msg) {
    Packet *pkt = (Packet *) msg;

    if(pkt->getKind()==11){
        if(pkt->getDestination()!=this->getParentModule()->getIndex()){
            int i=0;
            while(pkt->getArray(i)!=-1 && i < 299){
                i++;
            }
            pkt->setArray(i, this->getParentModule()->getIndex());
            send(pkt, "toLnk$o", 0);
        }else{
            getRoutingVector(pkt);
            arrived = true;
            delete(pkt);
        }
    }// All msg (events) on net are packets
     // If this node is the final destination, send to App
    else if (pkt->getDestination() == this->getParentModule()->getIndex()) {
        send(msg, "toApp$o");
    // If not, forward the packet to some else... to who?
    }
    else if(arrived) {
        int destination = pkt->getDestination();
        int pos=0;
        for(int i=0; i<nodes-1; i++){
            if(routingVector[i]==destination){
                pos=i;
                break;
            }
        }
        int out = (pos<nodes/2)? 0 : 1;
        send(msg, "toLnk$o", out);
        }
   }

