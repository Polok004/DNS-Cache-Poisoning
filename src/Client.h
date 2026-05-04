/*
 * Client.h
 *
 *  Created on: Sep 26, 2025
 *      Author: shoumikbarmanpolok
 */

#pragma once
#include <omnetpp.h>

using namespace omnetpp;

class Client : public cSimpleModule
{
  private:
    int clientPort;
    double queryInterval;
    std::string domain;
    cMessage *timer;
    unsigned int seq;
    int state;
    int pendingId;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
};
