/*
 * AuthoritativeServer.cc
 *
 *  Created on: Sep 26, 2025
 *      Author: shoumikbarmanpolok
 */
#include "AuthoritativeServer.h"
#include "DNS_m.h"

Define_Module(AuthoritativeServer);

void AuthoritativeServer::initialize()
{
    myDomain = par("domainName").stdstringValue();
    myAnswerIP = par("answerIP").stdstringValue();

    EV << "AuthoritativeServer initialized for domain '" << myDomain
       << "' with answer IP " << myAnswerIP << "\n";
}

void AuthoritativeServer::handleMessage(cMessage *msg)
{
    DNSMessage *m = check_and_cast<DNSMessage*>(msg);
    std::string type = m->getMsgType();
    std::string qn = m->getQname();

    if (type == "REQUEST") {
        // Send ACK back to resolver
        DNSMessage *ack = new DNSMessage("DNS-ack");
        ack->setId(m->getId());
        ack->setIsResponse(true); // ack-type response
        ack->setQname(qn.c_str());
        ack->setSrcPort(53);
        ack->setDestPort(m->getSrcPort());
        ack->setMsgType("ACK");
        send(ack, "out");
        EV << "[" << myDomain << "] ACK sent for id=" << m->getId() << "\n";
        delete m;
        return;
    }

    if (type == "ACCEPT") {
        // Client accepted ack, now send DATA (actual answer)
        DNSMessage *resp = new DNSMessage("DNS-data");
        resp->setId(m->getId());
        resp->setIsResponse(true);
        resp->setQname(qn.c_str());
        // if this server is authoritative for qn
        if (qn.find(myDomain) != std::string::npos) {
            resp->setAnswerIP(myAnswerIP.c_str());
            resp->setRcode(0);
            resp->setSignaturePresent(true);
            resp->setSignature(par("signatureValue").intValue());
            EV << "[" << myDomain << "] sending DATA answer for " << qn << "\n";
        } else {
            resp->setAnswerIP("");
            resp->setRcode(3);
            resp->setSignaturePresent(false);
            EV << "[" << myDomain << "] DATA: NXDOMAIN for " << qn << "\n";
        }
        resp->setSrcPort(53);
        resp->setDestPort(m->getSrcPort());
        resp->setMsgType("DATA");
        send(resp, "out");
        delete m;
        return;
    }

    // fallback
    delete m;
}

