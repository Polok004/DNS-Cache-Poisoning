/*
 * Resolver.cc
 *
 *  Created on: Sep 26, 2025
 *      Author: shoumikbarmanpolok
 */

#include "Resolver.h"
#include "DNS_m.h"
#include <iostream>

Define_Module(Resolver);

void Resolver::initialize()
{
    EV << "Resolver initialized with " << gateSize("toAuth") << " authoritative server(s)\n";

    if (hasPar("queryTimeout")) defaultQueryTimeout = SimTime(par("queryTimeout").doubleValue());
    if (hasPar("floodThreshold")) floodThreshold = par("floodThreshold").intValue();
    if (hasPar("floodWindow")) floodWindow = SimTime(par("floodWindow").doubleValue());
    if (hasPar("busyDuration")) busyDuration = SimTime(par("busyDuration").doubleValue());
    if (hasPar("preAuthDelay")) preAuthDelay = SimTime(par("preAuthDelay").doubleValue());

    EV << "Using queryTimeout=" << defaultQueryTimeout
       << " floodThreshold=" << floodThreshold
       << " floodWindow=" << floodWindow
       << " busyDuration=" << busyDuration
       << " preAuthDelay=" << preAuthDelay << "\n";

    for (int i = 0; i < gateSize("toAuth"); ++i) {
        cGate *g = gate("toAuth", i)->getNextGate();
        if (g && g->getOwnerModule()) {
            cModule *auth = g->getOwnerModule();
            if (auth->hasPar("domainName")) {
                std::string d = auth->par("domainName").stdstringValue();
                domainToServer[d] = i;
                EV << "Mapped domain '" << d << "' -> authServer[" << i << "]\n";
            }
        }
    }

    busy = false;
    busyTimer = nullptr;
    attackerArrivals.clear();
    queuedQueries.clear();
}

void Resolver::startBusy(simtime_t duration)
{
    if (busyTimer) {
        cancelAndDelete(busyTimer);
        busyTimer = nullptr;
    }
    busy = true;
    busyTimer = new cMessage("resolver-busy-timer");
    scheduleAt(simTime() + duration, busyTimer);
    EV << "Resolver entering/extending busy state until " << simTime() + duration
       << " (duration=" << duration << ")\n";

    // NEW FIX: cancel all scheduled sendToAuthTimer and re-queue
    int cancelled = 0;
    for (auto &entry : outstandingQueries) {
        Outstanding &o = entry.second;
        if (o.sendToAuthTimer) {
            cancelAndDelete(o.sendToAuthTimer);
            o.sendToAuthTimer = nullptr;
            if (o.pendingMsg) {
                queuedQueries.insert(o.pendingMsg);
                o.pendingMsg = nullptr;
            }
            cancelled++;
        }
    }
    if (cancelled > 0)
        EV << "startBusy(): Cancelled and re-queued " << cancelled
           << " pending sendToAuth timers\n";
}


void Resolver::stopBusy()
{
    EV << "Resolver busy period ended — flushing queued queries (" << queuedQueries.getLength() << ")\n";
    busy = false;

    if (busyTimer) { cancelAndDelete(busyTimer); busyTimer = nullptr; }

    while (!queuedQueries.isEmpty()) {
        cMessage *m = (cMessage*)queuedQueries.pop();
        DNSMessage *dns = check_and_cast<DNSMessage*>(m);
        processClientQuery(dns, dns->getArrivalGate());
    }

    attackerArrivals.clear();
}

void Resolver::processClientQuery(DNSMessage *dns, cGate *arrival)
{
    if (busy) {
        EV << "Resolver is busy — queuing client message id=" << dns->getId() << " qname=" << dns->getQname() << "\n";
        queuedQueries.insert(dns);
        return;
    }

    std::string qname = dns->getQname();
    int id = dns->getId();
    int srcPort = dns->getSrcPort();
    std::string msgType = dns->getMsgType();
    std::string arrivalGateName = arrival ? arrival->getName() : "";
    int arrivalIndex = arrival ? arrival->getIndex() : -1;

    EV << "Resolver processing client msg (id=" << id << ", qname=" << qname
       << ", msgType=" << msgType << ", arrival=" << arrivalGateName << ")\n";

    // create outstanding entry + per-query timeout
    QueryKey key = makeKey(id, srcPort, arrivalIndex);
    Outstanding o;
    o.arrivalGate = arrival;
    o.qname = qname;
    o.srcPort = srcPort;
    o.timeout = new cMessage("resolver-query-timeout");
    o.pendingMsg = dns;
    o.sendToAuthTimer = new cMessage("resolver-send-to-auth");
    outstandingQueries.emplace(key, o);

    // schedule timers
    auto it = outstandingQueries.find(key);
    if (it != outstandingQueries.end()) {
        Outstanding &stored = it->second;
        scheduleAt(simTime() + defaultQueryTimeout, stored.timeout);
        scheduleAt(simTime() + preAuthDelay, stored.sendToAuthTimer);
    } else {
        delete dns;
        return;
    }

    // Immediate COPY to attacker (optional)
    bool fromClient = (arrivalGateName.find("in") != std::string::npos ||
                       arrivalGateName.find("in[") != std::string::npos ||
                       arrivalGateName.find("fromClient") != std::string::npos);

    if (gate("toAttacker")->isConnected() && fromClient && msgType == "REQUEST") {
        DNSMessage *copyForAttacker = dns->dup();
        EV << "Resolver: immediate COPY of REQUEST id=" << id << " sent to attacker\n";
        send(copyForAttacker, "toAttacker");
    }
}

void Resolver::handleSendToAuthTimer(cMessage *timer)
{
    for (auto it = outstandingQueries.begin(); it != outstandingQueries.end(); ++it) {
        Outstanding &o = it->second;
        if (o.sendToAuthTimer == timer) {
            o.sendToAuthTimer = nullptr;

            if (busy) {
                if (o.pendingMsg) {
                    EV << "sendToAuthTimer fired but resolver busy — re-queueing pending msg id="
                       << o.pendingMsg->getId() << "\n";
                    queuedQueries.insert(o.pendingMsg);
                    o.pendingMsg = nullptr;
                }
                return;
            }

            if (!o.pendingMsg) return;

            DNSMessage *dnsToSend = o.pendingMsg;
            o.pendingMsg = nullptr;

            int serverIndex = -1;
            auto itDom = domainToServer.find(o.qname);
            if (itDom != domainToServer.end()) serverIndex = itDom->second;

            if (serverIndex >= 0 && serverIndex < gateSize("toAuth")) {
                EV << "sendToAuthTimer: forwarding msg id=" << dnsToSend->getId()
                   << " to auth[" << serverIndex << "]\n";
                send(dnsToSend, "toAuth", serverIndex);
            } else {
                EV << "sendToAuthTimer: no matching authoritative server for '"
                   << o.qname << "' — dropping\n";
                delete dnsToSend;
            }
            return;
        }
    }
    delete timer;
}

void Resolver::handleMessage(cMessage *msg)
{
    // Self-message handling
    if (msg->isSelfMessage()) {
        if (msg == busyTimer) { busyTimer = nullptr; stopBusy(); return; }

        for (auto &entry : outstandingQueries) {
            Outstanding &o = entry.second;
            if (o.sendToAuthTimer == msg) { handleSendToAuthTimer(msg); return; }
        }

        for (auto it = outstandingQueries.begin(); it != outstandingQueries.end(); ++it) {
            Outstanding &o = it->second;
            if (o.timeout == msg) {
                EV << "Resolver: timeout for id=" << it->first.id << " — cleaning up\n";
                if (o.pendingMsg) { delete o.pendingMsg; o.pendingMsg = nullptr; }
                if (o.sendToAuthTimer) { cancelAndDelete(o.sendToAuthTimer); o.sendToAuthTimer = nullptr; }
                o.timeout = nullptr;
                outstandingQueries.erase(it);
                delete msg;
                return;
            }
        }

        delete msg;
        return;
    }

    DNSMessage *dns = check_and_cast<DNSMessage*>(msg);
    cGate *arrival = msg->getArrivalGate();
    std::string arrivalGateName = arrival ? arrival->getName() : "";
    std::string msgType = dns->getMsgType();

    bool arrivedFromAuth = (arrivalGateName.find("fromAuth") != std::string::npos);
    bool arrivedFromAttacker = (arrivalGateName.find("fromAttacker") != std::string::npos);
    bool arrivedFromClient = (!arrivedFromAuth && !arrivedFromAttacker);

    if (arrivedFromAttacker && dns->isResponse() && !dns->getSignaturePresent()) {
        attackerArrivals.push_back(simTime());
        while (!attackerArrivals.empty() && simTime() - attackerArrivals.front() > floodWindow)
            attackerArrivals.pop_front();

        EV << "Resolver: observed forged response from attacker (count=" << attackerArrivals.size() << ")\n";

        if (!busy && (int)attackerArrivals.size() >= floodThreshold) {
            EV << "Resolver: flood detected — entering busy for " << busyDuration << "\n";
            startBusy(busyDuration);
        } else if (busy) {
            EV << "Resolver: forged response arrived while busy — extending busy\n";
            startBusy(busyDuration);
        }

        delete dns;
        return;
    }

    if (arrivedFromAttacker && dns->isResponse()) {
        EV << "Resolver: dropping response from attacker (msgType=" << msgType << ")\n";
        delete dns;
        return;
    }

    if (arrivedFromAuth && dns->isResponse()) {
        if (busy) {
            EV << "Resolver is busy — dropping auth response id=" << dns->getId() << "\n";
            delete dns;
            return;
        }

        int id = dns->getId();
        int respDestPort = dns->getDestPort();
        std::string respQname = dns->getQname();

        QueryKey matchedKey{};
        bool matched = false;
        for (const auto &entry : outstandingQueries) {
            const QueryKey &k = entry.first;
            const Outstanding &o = entry.second;
            if (k.id != id) continue;
            if (o.srcPort != -1 && respDestPort != o.srcPort) continue;
            if (o.qname != respQname) continue;
            matchedKey = k;
            matched = true;
            break;
        }

        if (!matched) { EV << "Resolver: unsolicited/nomatch response — dropping\n"; delete dns; return; }

        auto it = outstandingQueries.find(matchedKey);
        if (it == outstandingQueries.end()) { delete dns; return; }

        Outstanding &o = it->second;
        int clientIndex = o.arrivalGate ? o.arrivalGate->getIndex() : -1;
        if (clientIndex >= 0 && clientIndex < gateSize("out")) {
            EV << "Resolver forwarding validated response id=" << id << " to client out[" << clientIndex << "]\n";
            send(dns, "out", clientIndex);
        } else { delete dns; }

        if (o.timeout) { cancelAndDelete(o.timeout); o.timeout = nullptr; }
        if (o.sendToAuthTimer) { cancelAndDelete(o.sendToAuthTimer); o.sendToAuthTimer = nullptr; }
        if (o.pendingMsg) { delete o.pendingMsg; o.pendingMsg = nullptr; }

        outstandingQueries.erase(it);
        return;
    }

    if (arrivedFromClient) { processClientQuery(dns, arrival); return; }

    delete dns;
}
