//
// Generated file, do not edit! Created by opp_msgtool 6.2 from DNS.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "DNS_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

Register_Class(DNSMessage)

DNSMessage::DNSMessage(const char *name, short kind) : ::omnetpp::cPacket(name, kind)
{
}

DNSMessage::DNSMessage(const DNSMessage& other) : ::omnetpp::cPacket(other)
{
    copy(other);
}

DNSMessage::~DNSMessage()
{
}

DNSMessage& DNSMessage::operator=(const DNSMessage& other)
{
    if (this == &other) return *this;
    ::omnetpp::cPacket::operator=(other);
    copy(other);
    return *this;
}

void DNSMessage::copy(const DNSMessage& other)
{
    this->id = other.id;
    this->qname = other.qname;
    this->qtype = other.qtype;
    this->isResponse_ = other.isResponse_;
    this->answerIP = other.answerIP;
    this->ttl = other.ttl;
    this->srcPort = other.srcPort;
    this->destPort = other.destPort;
    this->signature = other.signature;
    this->signaturePresent = other.signaturePresent;
    this->rcode = other.rcode;
    this->msgType = other.msgType;
}

void DNSMessage::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cPacket::parsimPack(b);
    doParsimPacking(b,this->id);
    doParsimPacking(b,this->qname);
    doParsimPacking(b,this->qtype);
    doParsimPacking(b,this->isResponse_);
    doParsimPacking(b,this->answerIP);
    doParsimPacking(b,this->ttl);
    doParsimPacking(b,this->srcPort);
    doParsimPacking(b,this->destPort);
    doParsimPacking(b,this->signature);
    doParsimPacking(b,this->signaturePresent);
    doParsimPacking(b,this->rcode);
    doParsimPacking(b,this->msgType);
}

void DNSMessage::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->id);
    doParsimUnpacking(b,this->qname);
    doParsimUnpacking(b,this->qtype);
    doParsimUnpacking(b,this->isResponse_);
    doParsimUnpacking(b,this->answerIP);
    doParsimUnpacking(b,this->ttl);
    doParsimUnpacking(b,this->srcPort);
    doParsimUnpacking(b,this->destPort);
    doParsimUnpacking(b,this->signature);
    doParsimUnpacking(b,this->signaturePresent);
    doParsimUnpacking(b,this->rcode);
    doParsimUnpacking(b,this->msgType);
}

int DNSMessage::getId() const
{
    return this->id;
}

void DNSMessage::setId(int id)
{
    this->id = id;
}

const char * DNSMessage::getQname() const
{
    return this->qname.c_str();
}

void DNSMessage::setQname(const char * qname)
{
    this->qname = qname;
}

int DNSMessage::getQtype() const
{
    return this->qtype;
}

void DNSMessage::setQtype(int qtype)
{
    this->qtype = qtype;
}

bool DNSMessage::isResponse() const
{
    return this->isResponse_;
}

void DNSMessage::setIsResponse(bool isResponse)
{
    this->isResponse_ = isResponse;
}

const char * DNSMessage::getAnswerIP() const
{
    return this->answerIP.c_str();
}

void DNSMessage::setAnswerIP(const char * answerIP)
{
    this->answerIP = answerIP;
}

int DNSMessage::getTtl() const
{
    return this->ttl;
}

void DNSMessage::setTtl(int ttl)
{
    this->ttl = ttl;
}

int DNSMessage::getSrcPort() const
{
    return this->srcPort;
}

void DNSMessage::setSrcPort(int srcPort)
{
    this->srcPort = srcPort;
}

int DNSMessage::getDestPort() const
{
    return this->destPort;
}

void DNSMessage::setDestPort(int destPort)
{
    this->destPort = destPort;
}

int DNSMessage::getSignature() const
{
    return this->signature;
}

void DNSMessage::setSignature(int signature)
{
    this->signature = signature;
}

bool DNSMessage::getSignaturePresent() const
{
    return this->signaturePresent;
}

void DNSMessage::setSignaturePresent(bool signaturePresent)
{
    this->signaturePresent = signaturePresent;
}

int DNSMessage::getRcode() const
{
    return this->rcode;
}

void DNSMessage::setRcode(int rcode)
{
    this->rcode = rcode;
}

const char * DNSMessage::getMsgType() const
{
    return this->msgType.c_str();
}

void DNSMessage::setMsgType(const char * msgType)
{
    this->msgType = msgType;
}

class DNSMessageDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_id,
        FIELD_qname,
        FIELD_qtype,
        FIELD_isResponse,
        FIELD_answerIP,
        FIELD_ttl,
        FIELD_srcPort,
        FIELD_destPort,
        FIELD_signature,
        FIELD_signaturePresent,
        FIELD_rcode,
        FIELD_msgType,
    };
  public:
    DNSMessageDescriptor();
    virtual ~DNSMessageDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(DNSMessageDescriptor)

DNSMessageDescriptor::DNSMessageDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(DNSMessage)), "omnetpp::cPacket")
{
    propertyNames = nullptr;
}

DNSMessageDescriptor::~DNSMessageDescriptor()
{
    delete[] propertyNames;
}

bool DNSMessageDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<DNSMessage *>(obj)!=nullptr;
}

const char **DNSMessageDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *DNSMessageDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int DNSMessageDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 12+base->getFieldCount() : 12;
}

unsigned int DNSMessageDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_id
        FD_ISEDITABLE,    // FIELD_qname
        FD_ISEDITABLE,    // FIELD_qtype
        FD_ISEDITABLE,    // FIELD_isResponse
        FD_ISEDITABLE,    // FIELD_answerIP
        FD_ISEDITABLE,    // FIELD_ttl
        FD_ISEDITABLE,    // FIELD_srcPort
        FD_ISEDITABLE,    // FIELD_destPort
        FD_ISEDITABLE,    // FIELD_signature
        FD_ISEDITABLE,    // FIELD_signaturePresent
        FD_ISEDITABLE,    // FIELD_rcode
        FD_ISEDITABLE,    // FIELD_msgType
    };
    return (field >= 0 && field < 12) ? fieldTypeFlags[field] : 0;
}

const char *DNSMessageDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "id",
        "qname",
        "qtype",
        "isResponse",
        "answerIP",
        "ttl",
        "srcPort",
        "destPort",
        "signature",
        "signaturePresent",
        "rcode",
        "msgType",
    };
    return (field >= 0 && field < 12) ? fieldNames[field] : nullptr;
}

int DNSMessageDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "id") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "qname") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "qtype") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "isResponse") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "answerIP") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "ttl") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "srcPort") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "destPort") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "signature") == 0) return baseIndex + 8;
    if (strcmp(fieldName, "signaturePresent") == 0) return baseIndex + 9;
    if (strcmp(fieldName, "rcode") == 0) return baseIndex + 10;
    if (strcmp(fieldName, "msgType") == 0) return baseIndex + 11;
    return base ? base->findField(fieldName) : -1;
}

const char *DNSMessageDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_id
        "string",    // FIELD_qname
        "int",    // FIELD_qtype
        "bool",    // FIELD_isResponse
        "string",    // FIELD_answerIP
        "int",    // FIELD_ttl
        "int",    // FIELD_srcPort
        "int",    // FIELD_destPort
        "int",    // FIELD_signature
        "bool",    // FIELD_signaturePresent
        "int",    // FIELD_rcode
        "string",    // FIELD_msgType
    };
    return (field >= 0 && field < 12) ? fieldTypeStrings[field] : nullptr;
}

const char **DNSMessageDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *DNSMessageDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int DNSMessageDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void DNSMessageDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'DNSMessage'", field);
    }
}

const char *DNSMessageDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string DNSMessageDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        case FIELD_id: return long2string(pp->getId());
        case FIELD_qname: return oppstring2string(pp->getQname());
        case FIELD_qtype: return long2string(pp->getQtype());
        case FIELD_isResponse: return bool2string(pp->isResponse());
        case FIELD_answerIP: return oppstring2string(pp->getAnswerIP());
        case FIELD_ttl: return long2string(pp->getTtl());
        case FIELD_srcPort: return long2string(pp->getSrcPort());
        case FIELD_destPort: return long2string(pp->getDestPort());
        case FIELD_signature: return long2string(pp->getSignature());
        case FIELD_signaturePresent: return bool2string(pp->getSignaturePresent());
        case FIELD_rcode: return long2string(pp->getRcode());
        case FIELD_msgType: return oppstring2string(pp->getMsgType());
        default: return "";
    }
}

void DNSMessageDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        case FIELD_id: pp->setId(string2long(value)); break;
        case FIELD_qname: pp->setQname((value)); break;
        case FIELD_qtype: pp->setQtype(string2long(value)); break;
        case FIELD_isResponse: pp->setIsResponse(string2bool(value)); break;
        case FIELD_answerIP: pp->setAnswerIP((value)); break;
        case FIELD_ttl: pp->setTtl(string2long(value)); break;
        case FIELD_srcPort: pp->setSrcPort(string2long(value)); break;
        case FIELD_destPort: pp->setDestPort(string2long(value)); break;
        case FIELD_signature: pp->setSignature(string2long(value)); break;
        case FIELD_signaturePresent: pp->setSignaturePresent(string2bool(value)); break;
        case FIELD_rcode: pp->setRcode(string2long(value)); break;
        case FIELD_msgType: pp->setMsgType((value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DNSMessage'", field);
    }
}

omnetpp::cValue DNSMessageDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        case FIELD_id: return pp->getId();
        case FIELD_qname: return pp->getQname();
        case FIELD_qtype: return pp->getQtype();
        case FIELD_isResponse: return pp->isResponse();
        case FIELD_answerIP: return pp->getAnswerIP();
        case FIELD_ttl: return pp->getTtl();
        case FIELD_srcPort: return pp->getSrcPort();
        case FIELD_destPort: return pp->getDestPort();
        case FIELD_signature: return pp->getSignature();
        case FIELD_signaturePresent: return pp->getSignaturePresent();
        case FIELD_rcode: return pp->getRcode();
        case FIELD_msgType: return pp->getMsgType();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'DNSMessage' as cValue -- field index out of range?", field);
    }
}

void DNSMessageDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        case FIELD_id: pp->setId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_qname: pp->setQname(value.stringValue()); break;
        case FIELD_qtype: pp->setQtype(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_isResponse: pp->setIsResponse(value.boolValue()); break;
        case FIELD_answerIP: pp->setAnswerIP(value.stringValue()); break;
        case FIELD_ttl: pp->setTtl(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_srcPort: pp->setSrcPort(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_destPort: pp->setDestPort(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_signature: pp->setSignature(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_signaturePresent: pp->setSignaturePresent(value.boolValue()); break;
        case FIELD_rcode: pp->setRcode(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_msgType: pp->setMsgType(value.stringValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DNSMessage'", field);
    }
}

const char *DNSMessageDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr DNSMessageDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void DNSMessageDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    DNSMessage *pp = omnetpp::fromAnyPtr<DNSMessage>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'DNSMessage'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

