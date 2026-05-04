//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
// 

//
// TODO generated message class
//
// DNSMessage.msg
// OMNeT++ message definition for DNS simulation

cplusplus {{
    #include <string>
}}

packet DNSMessage
{
    int id;                // transaction ID
    string qname;          // queried domain
    int qtype;             // query type (1=A)
    bool isResponse;       // true if response (legacy flag)
    string answerIP;       // IP in response
    int ttl;               // time to live
    int srcPort;           // simulated source port
    int destPort;          // simulated dest port
    int signature;         // fake signature (0 if none)
    bool signaturePresent; // if signature included
    int rcode;
    string msgType;        // NEW: "REQUEST", "ACK", "ACCEPT", "DATA"
}

