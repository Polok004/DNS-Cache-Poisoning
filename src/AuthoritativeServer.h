/*
 * AuthoritativeServer.h
 *
 *  Created on: Sep 26, 2025
 *      Author: shoumikbarmanpolok
 */
#include <omnetpp.h>
#include <string>

using namespace omnetpp;

class AuthoritativeServer : public cSimpleModule
{
  private:
    std::string myDomain;
    std::string myAnswerIP;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};
