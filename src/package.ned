package dnsproject;

simple Client
{
    parameters:
        int clientPort;
        double queryInterval @unit(s);
        string domain;
    gates:
        output out;
        input in;
}

simple Resolver
{
    gates:
        input in[];          // from clients
        output out[];        // to clients
        output toAuth[];     // to multiple authoritative servers
        output toAttacker;   // to attacker
        input fromAuth[];    // from multiple authoritative servers
        input fromAttacker;
}

simple AuthoritativeServer
{
    parameters:
        string domainName;
        string answerIP;
        int signatureValue = default(12345);
    gates:
        input in;
        output out;
}

simple Attacker
{
    parameters:
        int numForgeriesPerQuery = default(50);   // how many forged replies per observed query
        double forgeryDelay = default(0);
        int maxAttempts = default(10);
    gates:
        input in;
        output out;
}
