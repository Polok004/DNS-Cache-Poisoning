// Attacker.cc
#include "Attacker.h"
#include "DNS_m.h"
#include <string>

Define_Module(Attacker);

void Attacker::initialize()
{
    if (hasPar("numForgeriesPerQuery")) numForgeriesPerQuery = par("numForgeriesPerQuery").intValue();
    if (hasPar("forgeryDelay")) forgeryDelay = par("forgeryDelay").doubleValue();
    if (hasPar("maxAttempts")) maxAttempts = par("maxAttempts").intValue();
    if (hasPar("enableDoS")) enableDoS = par("enableDoS").boolValue();
    if (hasPar("dosDuration")) dosDuration = par("dosDuration").doubleValue();

    attemptCount = 0;
    lastQueryId = -1;
    queryActive = false;

    sendTimer = new cMessage("attacker-send-timer");

    EV << "Attacker initialized (numForgeries=" << numForgeriesPerQuery
       << ", forgeryDelay=" << forgeryDelay << "s, maxAttempts=" << maxAttempts
       << ", enableDoS=" << (enableDoS ? "true" : "false")
       << ", dosDuration=" << dosDuration << "s)\n";
}

void Attacker::handleMessage(cMessage *msg)
{
    if (msg == sendTimer) {
        trySendNext();
        return;
    }

    // incoming copy of query from resolver
    DNSMessage *q = check_and_cast<DNSMessage*>(msg);

    // clear any old pending for cleanliness
    while (!pending.isEmpty()) delete (cMessage*)pending.pop();

    lastQueryId = q->getId();
    queryActive = true;
    attemptCount = 0;

    EV << "Attacker RECEIVED query id=" << lastQueryId << " qname=" << q->getQname() << "\n";

    // Immediately send a small DOS control message so resolver can enter busy quickly
    if (enableDoS) {
        DNSMessage *dos = new DNSMessage("DOS-start");
        dos->setMsgType("DOS");
        dos->setIsResponse(true); // keeps resolver's response checks simple
        dos->setSignaturePresent(false); // count as forged by resolver
        dos->setId(lastQueryId);
        dos->setSrcPort(0);
        dos->setDestPort(0);
        send(dos, "out");
        EV << "Attacker: sent immediate DOS control msg\n";
    }

    // Prepare forged responses (small burst)
    for (int i = 0; i < numForgeriesPerQuery; ++i) {
        DNSMessage *forg = new DNSMessage("DNS-forged-response");
        forg->setIsResponse(true);
        forg->setQname(q->getQname());
        forg->setId(i == 0 ? lastQueryId : intuniform(0, 65535));
        forg->setAnswerIP("198.51.100.66");
        forg->setRcode(0);
        forg->setSignaturePresent(false);
        forg->setSrcPort(53);
        forg->setDestPort(q->getSrcPort());
        forg->setByteLength(512);

        // minimal jitter, small spacing so the flood is short but intense
        long micro = (long)((forgeryDelay + uniform(0, 0.0003) + i * 0.00002) * 1e6);
        forg->setKind(micro);

        pending.insert(forg);
    }

    delete q;
    trySendNext();
}

void Attacker::trySendNext()
{
    if (pending.isEmpty()) {
        queryActive = false;
        lastQueryId = -1;
        return;
    }

    // ensure output gate exists
    cGate *outGate = gate("out");
    if (!outGate || !outGate->isConnected()) {
        while (!pending.isEmpty()) delete (cMessage*)pending.pop();
        queryActive = false;
        lastQueryId = -1;
        return;
    }

    // respect channel transmission finish time
    cChannel *chan = outGate->getTransmissionChannel();
    simtime_t txFinish = chan ? chan->getTransmissionFinishTime() : SIMTIME_ZERO;
    if (txFinish > simTime()) {
        if (!sendTimer->isScheduled())
            scheduleAt(txFinish + SimTime(1e-6), sendTimer);
        return;
    }

    DNSMessage *pkt = check_and_cast<DNSMessage*>(pending.pop());
    long micro = pkt->getKind();
    simtime_t delay = simtime_t(micro / 1e6);

    attemptCount++;
    EV << "Attacker: sending forged attempt #" << attemptCount << " (txid=" << pkt->getId() << ")\n";

    sendDelayed(pkt, delay, "out");

    // schedule next quickly to make burst short
    if (!pending.isEmpty()) scheduleAt(simTime() + SimTime(1e-6), sendTimer);
}

void Attacker::finish()
{
    if (sendTimer) { cancelAndDelete(sendTimer); sendTimer = nullptr; }
    while (!pending.isEmpty()) delete (cMessage*)pending.pop();
}
