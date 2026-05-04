/*
 * Resolver.h
 *
 *  Created on: Sep 26, 2025
 *      Author: shoumikbarmanpolok
 */
#pragma once

#include <omnetpp.h>
#include <unordered_map>
#include <map>
#include <string>
#include <deque>

using namespace omnetpp;

// forward-declare DNSMessage (generated from your packet)
class DNSMessage;

struct Outstanding {
    cGate *arrivalGate = nullptr; // pointer to resolver input gate where query came from
    std::string qname;            // query name requested
    int srcPort = -1;             // original client's source port
    cMessage *timeout = nullptr;  // per-query timeout timer

    // support delayed send-to-auth and storing original message
    DNSMessage *pendingMsg = nullptr;      // original DNSMessage pointer (owned until sent or deleted)
    cMessage *sendToAuthTimer = nullptr;   // per-query timer to forward to auth (allows preAuth window)
};

struct QueryKey {
    int id = 0;
    int srcPort = 0;
    int clientGateIndex = 0;

    bool operator==(QueryKey const& o) const noexcept {
        return id == o.id && srcPort == o.srcPort && clientGateIndex == o.clientGateIndex;
    }
};

struct QueryKeyHash {
    std::size_t operator()(QueryKey const& k) const noexcept {
        uint64_t v = ((uint64_t)(uint32_t)k.id << 32) ^ ((uint64_t)(uint32_t)k.srcPort << 16) ^ (uint64_t)(uint32_t)k.clientGateIndex;
        return std::hash<uint64_t>()(v);
    }
};

class Resolver : public cSimpleModule
{
  private:
    std::unordered_map<QueryKey, Outstanding, QueryKeyHash> outstandingQueries;
    std::map<std::string,int> domainToServer;                // domain -> toAuth index
    simtime_t defaultQueryTimeout = SimTime(0.5);

    // DoS / flood detection state
    bool busy = false;
    cQueue queuedQueries;            // store DNSMessage* of queries that arrived while busy
    cMessage *busyTimer = nullptr;    // timer for end-of-busy

    // flood detection
    std::deque<simtime_t> attackerArrivals;
    int floodThreshold = 3;
    simtime_t floodWindow = SimTime(0.05);
    simtime_t busyDuration = SimTime(0.2);

    // small delay to allow attacker to trigger busy (configurable)
    simtime_t preAuthDelay = SimTime(0.0001);

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;

    QueryKey makeKey(int id, int srcPort, int clientGateIndex) const {
        QueryKey k; k.id = id; k.srcPort = srcPort; k.clientGateIndex = clientGateIndex; return k;
    }

    // helper to process a client query (schedules send-to-auth timer and attacker copy)
    void processClientQuery(DNSMessage *dns, cGate *arrival);

    // helper called when a send-to-auth timer fires
    void handleSendToAuthTimer(cMessage *timer);

    // helper to start busy for duration seconds
    void startBusy(simtime_t duration);

    // helper to stop busy and flush queued queries
    void stopBusy();
};
