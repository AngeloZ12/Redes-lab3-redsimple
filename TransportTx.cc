#ifndef TRANSPORTTX
#define TRANSPORTTX

#include <string.h>
#include <omnetpp.h>
#include "FeedbackPkt_m.h"
#include <queue>


using namespace omnetpp;

const double timeout = 0.1;



class TransportTx: public cSimpleModule {
private:
    cQueue buffer;
    cMessage* endServiceEvent;
    cMessage* congestionEvent;
    cOutVector bufferSizeVector;
    simtime_t serviceTime;
    std::queue<int> bufferIds;


    double rateRegulator;
    double lastCong;


    void enqueuePacket(cMessage *msg);
    void handleCongestion();


public:
    TransportTx();
    virtual ~TransportTx();
protected:
    virtual void initialize();
    virtual void finish();
    virtual void handleMessage(cMessage* msg);


};
Define_Module(TransportTx);

TransportTx::TransportTx(){
    endServiceEvent=NULL;
    congestionEvent = NULL;
}

TransportTx::~TransportTx(){
    cancelAndDelete(endServiceEvent);
    cancelAndDelete(congestionEvent);
}

void TransportTx::initialize(){
    buffer.setName("Buffer Emisor");
    //bufferIds.setName("Buffer id Paquetes");
    endServiceEvent = new cMessage("EndService");
    congestionEvent= new cMessage("CongestionTimeout");
    bufferSizeVector.setName("BufferSize");
    rateRegulator = 0;
    lastCong= 0;



}

void TransportTx::finish(){

}




void TransportTx:: handleCongestion(){

    cancelEvent(endServiceEvent);

    if(!congestionEvent->isScheduled()){
        scheduleAt(simTime()+ timeout, congestionEvent);
    }





}

void TransportTx::enqueuePacket(cMessage *msg){
    if (buffer.getLength() >= par("bufferSize").doubleValue()) {
        // Drop the packet
        delete msg;
    }

    buffer.insert(msg);
    bufferSizeVector.record(buffer.getLength());
    if(!endServiceEvent->isScheduled()){
        scheduleAt(simTime(),endServiceEvent);
    }

}




void TransportTx::handleMessage(cMessage* msg){
    bufferSizeVector.record(buffer.getLength());

    int idPktSent;



    if(msg->getKind()==2){
        FeedbackPkt* feedbackpkt = (FeedbackPkt*) msg;
        int idGot = feedbackpkt->getIdAck();
        int idExpected;
        if(!bufferIds.empty()){
            idExpected = bufferIds.front();
            bufferIds.pop();
        }
        if(feedbackpkt->getBufferRxFull()){
            handleCongestion();
        }
        if(feedbackpkt->getOverUmbral()){
            rateRegulator += 0.1;
        }

        else if((idGot != idExpected)) {
            rateRegulator += 0.5;
            while(idGot != idExpected && !(bufferIds.empty())){
                idExpected = bufferIds.front();
                bufferIds.pop();

            }

        }
        else if(!(feedbackpkt->getOverUmbral()) && rateRegulator > 0.1) {
            rateRegulator = 0.1 ;
        }




    }

    else if (msg==congestionEvent){
        if (!buffer.isEmpty() && !endServiceEvent->isScheduled()){
            scheduleAt(simTime(),endServiceEvent);
        }
    }
    else if(msg==endServiceEvent){
        // if packet in buffer, send next one
            if (!buffer.isEmpty()) {
                // dequeue packet
                cPacket *pkt = (cPacket*) buffer.pop();
                idPktSent = pkt->getId() ;
                bufferIds.push(idPktSent);



                // send packet
                send(pkt, "toOut$o");
                serviceTime = pkt->getDuration();
                scheduleAt(simTime() + (serviceTime + (serviceTime * rateRegulator))   , endServiceEvent);
            }

        }
    else {
        enqueuePacket(msg);
    }
}







#endif
