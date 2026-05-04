/*
 * Client.cc
 *
 *  Created on: Sep 26, 2025
 *      Author: shoumikbarmanpolok
 */


#include "Client.h"
#include "DNS_m.h"
#include <random>

Define_Module(Client);

void Client::initialize()
{
    // in Client::initialize()
    clientPort = par("clientPort");
    queryInterval = par("queryInterval").doubleValue();
    domain = par("domain").stdstringValue();
    seq = 0;
    state = 0; // 0=idle,1=waitAck,2=waitData
    timer = new cMessage("sendQueryTimer");
    scheduleAt(simTime() + uniform(0, queryInterval), timer);
    EV << "Client initialized (port=" << clientPort << ", domain=" << domain << ")\n";

}

void Client::handleMessage(cMessage *msg)
{
    // in Client::handleMessage(cMessage *msg)
    if (msg == timer) {
        // start the handshake by sending REQUEST to resolver
        DNSMessage *req = new DNSMessage("DNS-request");
        int txId = intuniform(0, 65535);
        req->setId(txId & 0xFFFF);
        req->setQname(domain.c_str());
        req->setQtype(1);
        req->setIsResponse(false);
        req->setSrcPort(clientPort);
        req->setDestPort(53);         // to resolver/auth
        req->setSignaturePresent(false);
        req->setMsgType("REQUEST");   // NEW

        pendingId = req->getId();
        state = 1; // wait for ACK
        EV << "Client sent REQUEST id=" << req->getId() << " for " << domain << "\n";
        send(req, "out");

        // schedule next top-level transaction after queryInterval (independent)
        scheduleAt(simTime() + queryInterval, timer);
        return;
    }

    // otherwise it's a DNSMessage (response/ack/data)
    DNSMessage *dns = check_and_cast<DNSMessage*>(msg);
    std::string t = dns->getMsgType();

    if (t == "ACK" && state==1 && dns->getId()==(int)pendingId) {
        EV << "Client received ACK for id=" << dns->getId() << "\n";
        // send ACCEPT
        DNSMessage *acc = new DNSMessage("DNS-accept");
        acc->setId(dns->getId());
        acc->setQname(domain.c_str());
        acc->setIsResponse(false);
        acc->setSrcPort(clientPort);
        acc->setDestPort(53);
        acc->setMsgType("ACCEPT");
        send(acc, "out");
        state = 2; // waiting for DATA
        delete dns;
        return;
    }

    if (t == "DATA" && state==2 && dns->getId()==(int)pendingId) {
        EV << "Client received DATA for id=" << dns->getId()
           << " answer=" << dns->getAnswerIP()
           << " sigPresent=" << dns->getSignaturePresent() << "\n";
        // process data, reset state
        state = 0;
        delete dns;
        return;
    }

    // fallback: ignore/unexpected
    EV << "Client got unexpected message type=" << t << " id=" << dns->getId() << "\n";
    delete dns;

}

void Client::finish()
{
    cancelAndDelete(timer);
}
