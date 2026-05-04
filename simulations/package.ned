package dnsproject.simulations;

import dnsproject.*;

network DNSNet
{
    types:
        channel PlainChannel extends ned.DatarateChannel
        {
            datarate = 10Mbps;
            delay = 1ms;
        }

    submodules:
        resolver: Resolver {
            @display("p=263,295");
        }

        // MULTIPLE authoritative servers with parameters
       client[2]: Client {
    @display("p=100,300+i*50");
}

authServer[2]: AuthoritativeServer {
    parameters:
        domainName = (index == 0) ? "example.com" : "test.com";
        answerIP = (index == 0) ? "93.184.216.34" : "203.0.113.10";
        signatureValue = 12345;
    @display("p=300,150+index*80");
}


        attacker: Attacker {
            @display("p=450,350");
        }



    connections allowunconnected:
        // clients -> resolver
        client[0].out --> PlainChannel --> resolver.in++;
        client[1].out --> PlainChannel --> resolver.in++;

        // resolver -> clients
        resolver.out++ --> PlainChannel --> client[0].in;
        resolver.out++ --> PlainChannel --> client[1].in;

        // resolver -> multiple authServers
        resolver.toAuth++ --> PlainChannel --> authServer[0].in;
        resolver.toAuth++ --> PlainChannel --> authServer[1].in;

        // resolver -> attacker
        resolver.toAttacker --> PlainChannel --> attacker.in;

        // servers -> resolver
        authServer[0].out --> PlainChannel --> resolver.fromAuth++;
        authServer[1].out --> PlainChannel --> resolver.fromAuth++;

        attacker.out --> PlainChannel --> resolver.fromAttacker;
}
