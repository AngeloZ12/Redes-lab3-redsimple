#ifndef TRANSPORTRX
#define TRANSPORTRX

#include <string.h>
#include <omnetpp.h>
#include "FeedbackPkt_m.h"


using namespace omnetpp;

class TransportRx: public cSimpleModule {
private:
    cQueue bufferApp;
    cQueue bufferFeedback;
    cMessage *endServiceEvent;
    cMessage *endFeedbackEvent;
    simtime_t serviceTime;

    cOutVector bufferSizeVector;
    cOutVector packetDropVector;

    int packetsdropped;
    int id;
    double umbral; //variable para manejar el contro de congestion

    //funciones encargadas de la comunicacion con el emisor

    virtual void enqueueFeedback(cMessage *msg);
    virtual void sendFeedback();
    virtual void enqueuePacket(cMessage *msg);
public:
    TransportRx();
    virtual ~TransportRx();


protected:
    virtual void handleMessage(cMessage *msg);
    virtual void initialize();
    virtual void finish();



};

Define_Module(TransportRx);

TransportRx:: TransportRx(){
    endServiceEvent = NULL;
    endFeedbackEvent = NULL;

}
TransportRx:: ~TransportRx(){
    cancelAndDelete(endServiceEvent);
    cancelAndDelete(endFeedbackEvent);
}
void TransportRx:: initialize(){
    bufferApp.setName("buffer Receptor");
    bufferFeedback.setName("buffer to send Feedback");
    endServiceEvent = new cMessage ("End Service");
    endFeedbackEvent = new cMessage ("End Feedback");
    bufferSizeVector.setName("BufferSize");
    packetDropVector.setName("PacketsDropped");
    packetsdropped = 0;
    id = 0;
    umbral = par("bufferSize").doubleValue();




}

void TransportRx::finish(){ // A CHEQUEAR ESTA

}

void TransportRx::enqueueFeedback(cMessage *msg){
    // idea: si buffer no esta lleno mandar ack
    // si esta lleno mandar timeout
    bufferFeedback.insert(msg);

    if(!endFeedbackEvent->isScheduled()){
        scheduleAt(simTime(), endFeedbackEvent);
    }
}

void TransportRx::sendFeedback(){
    if(!bufferFeedback.isEmpty()){
        cPacket *pkt = (cPacket*) bufferFeedback.pop();
        //Envio el feedback
        send(pkt,"toOut$o");
    }
}

void TransportRx::enqueuePacket(cMessage *msg){
    double bufferAppMaxSize = par("bufferSize").doubleValue();
    umbral = bufferAppMaxSize * 0.97;
    id = msg->getId();


    if (bufferApp.getLength() >= bufferAppMaxSize){

            //drop the package
            delete msg;
            this-> bubble("package dropped");
            packetsdropped++;
            packetDropVector.record(packetsdropped);
            FeedbackPkt *feedbackpkt = new FeedbackPkt();
            feedbackpkt->setByteLength(20);
            feedbackpkt->setKind(2);
            feedbackpkt->setRemainingBuffer(0);
            feedbackpkt->setBufferRxFull(true); // Le decimos al emisor que deje de enviar
            enqueueFeedback(feedbackpkt);
            umbral = bufferAppMaxSize * 0.50 ;

    }
    else{
        //encolamos el mensaje
        bufferApp.insert(msg);

        FeedbackPkt *feedbackpkt = new FeedbackPkt();
        feedbackpkt->setByteLength(20);
        feedbackpkt->setKind(2);
        feedbackpkt->setRemainingBuffer (bufferAppMaxSize - bufferApp.getLength());
        feedbackpkt->setIdAck(id);


        //Le advertimos al emisor que vaya mas despacio
        if(bufferApp.getLength() >= umbral){
            feedbackpkt->setOverUmbral(true);

        }
        enqueueFeedback(feedbackpkt);




        if (!endServiceEvent->isScheduled()){
            scheduleAt(simTime(),endServiceEvent);
        }






    }



}

void TransportRx::handleMessage(cMessage *msg){
    bufferSizeVector.record(bufferApp.getLength());

    if(msg->getKind()== 2){
        enqueueFeedback(msg);
    }

    else{

        if(endServiceEvent == msg){
            if(!bufferApp.isEmpty()){
                cPacket *pkt = (cPacket*) bufferApp.pop();
                // send packet
                send(pkt, "toApp");
                serviceTime = pkt->getDuration();
                scheduleAt(simTime() + serviceTime, endServiceEvent);
            }

        }

        else if(endFeedbackEvent==msg){
            sendFeedback();

        }
        //if it is a data packet I must enqueue
        else{
            enqueuePacket(msg);


        }
    }
}

























#endif
