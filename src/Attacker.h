/*
 * Attacker.h
 *
 *  Created on: Sep 26, 2025
 *      Author: shoumikbarmanpolok
 */
/*
 * Attacker.h
 *
 *  Created on: Sep 26, 2025
 *      Author: shoumikbarmanpolok
 */

#ifndef __DNSPROJECT_ATTACKER_H
#define __DNSPROJECT_ATTACKER_H

#include <omnetpp.h>
#include <set>

using namespace omnetpp;

class DNSMessage;

class Attacker : public cSimpleModule
{
  private:
    int numForgeriesPerQuery = 50;
    double forgeryDelay = 0.0;
    int maxAttempts = 10;
    int attemptCount = 0;
    cMessage *sendTimer = nullptr;
    cQueue pending;
    bool enableDoS = false;
    double dosDuration = 0.0;

    // Per-query state
    int lastQueryId = -1;    // stores the txid of the query we are attacking
    bool queryActive = false;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
    void trySendNext();
};

#endif
