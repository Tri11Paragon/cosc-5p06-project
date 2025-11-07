//
// Generated file, do not edit! Created by opp_msgtool 6.2 from update_weights.msg.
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
#include "update_weights_m.h"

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

Register_Class(UpdateWeights)

UpdateWeights::UpdateWeights(const char *name, short kind) : ::omnetpp::cPacket(name, kind)
{
}

UpdateWeights::UpdateWeights(const UpdateWeights& other) : ::omnetpp::cPacket(other)
{
    copy(other);
}

UpdateWeights::~UpdateWeights()
{
    delete [] this->weights;
}

UpdateWeights& UpdateWeights::operator=(const UpdateWeights& other)
{
    if (this == &other) return *this;
    ::omnetpp::cPacket::operator=(other);
    copy(other);
    return *this;
}

void UpdateWeights::copy(const UpdateWeights& other)
{
    this->number_of_weights = other.number_of_weights;
    delete [] this->weights;
    this->weights = (other.weights_arraysize==0) ? nullptr : new float[other.weights_arraysize];
    weights_arraysize = other.weights_arraysize;
    for (size_t i = 0; i < weights_arraysize; i++) {
        this->weights[i] = other.weights[i];
    }
}

void UpdateWeights::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cPacket::parsimPack(b);
    doParsimPacking(b,this->number_of_weights);
    b->pack(weights_arraysize);
    doParsimArrayPacking(b,this->weights,weights_arraysize);
}

void UpdateWeights::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->number_of_weights);
    delete [] this->weights;
    b->unpack(weights_arraysize);
    if (weights_arraysize == 0) {
        this->weights = nullptr;
    } else {
        this->weights = new float[weights_arraysize];
        doParsimArrayUnpacking(b,this->weights,weights_arraysize);
    }
}

long UpdateWeights::getNumber_of_weights() const
{
    return this->number_of_weights;
}

void UpdateWeights::setNumber_of_weights(long number_of_weights)
{
    this->number_of_weights = number_of_weights;
}

size_t UpdateWeights::getWeightsArraySize() const
{
    return weights_arraysize;
}

float UpdateWeights::getWeights(size_t k) const
{
    if (k >= weights_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)weights_arraysize, (unsigned long)k);
    return this->weights[k];
}

void UpdateWeights::setWeightsArraySize(size_t newSize)
{
    float *weights2 = (newSize==0) ? nullptr : new float[newSize];
    size_t minSize = weights_arraysize < newSize ? weights_arraysize : newSize;
    for (size_t i = 0; i < minSize; i++)
        weights2[i] = this->weights[i];
    for (size_t i = minSize; i < newSize; i++)
        weights2[i] = 0;
    delete [] this->weights;
    this->weights = weights2;
    weights_arraysize = newSize;
}

void UpdateWeights::setWeights(size_t k, float weights)
{
    if (k >= weights_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)weights_arraysize, (unsigned long)k);
    this->weights[k] = weights;
}

void UpdateWeights::insertWeights(size_t k, float weights)
{
    if (k > weights_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)weights_arraysize, (unsigned long)k);
    size_t newSize = weights_arraysize + 1;
    float *weights2 = new float[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        weights2[i] = this->weights[i];
    weights2[k] = weights;
    for (i = k + 1; i < newSize; i++)
        weights2[i] = this->weights[i-1];
    delete [] this->weights;
    this->weights = weights2;
    weights_arraysize = newSize;
}

void UpdateWeights::appendWeights(float weights)
{
    insertWeights(weights_arraysize, weights);
}

void UpdateWeights::eraseWeights(size_t k)
{
    if (k >= weights_arraysize) throw omnetpp::cRuntimeError("Array of size %lu indexed by %lu", (unsigned long)weights_arraysize, (unsigned long)k);
    size_t newSize = weights_arraysize - 1;
    float *weights2 = (newSize == 0) ? nullptr : new float[newSize];
    size_t i;
    for (i = 0; i < k; i++)
        weights2[i] = this->weights[i];
    for (i = k; i < newSize; i++)
        weights2[i] = this->weights[i+1];
    delete [] this->weights;
    this->weights = weights2;
    weights_arraysize = newSize;
}

class UpdateWeightsDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_number_of_weights,
        FIELD_weights,
    };
  public:
    UpdateWeightsDescriptor();
    virtual ~UpdateWeightsDescriptor();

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

Register_ClassDescriptor(UpdateWeightsDescriptor)

UpdateWeightsDescriptor::UpdateWeightsDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(UpdateWeights)), "omnetpp::cPacket")
{
    propertyNames = nullptr;
}

UpdateWeightsDescriptor::~UpdateWeightsDescriptor()
{
    delete[] propertyNames;
}

bool UpdateWeightsDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<UpdateWeights *>(obj)!=nullptr;
}

const char **UpdateWeightsDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *UpdateWeightsDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int UpdateWeightsDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 2+base->getFieldCount() : 2;
}

unsigned int UpdateWeightsDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_number_of_weights
        FD_ISARRAY | FD_ISEDITABLE | FD_ISRESIZABLE,    // FIELD_weights
    };
    return (field >= 0 && field < 2) ? fieldTypeFlags[field] : 0;
}

const char *UpdateWeightsDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "number_of_weights",
        "weights",
    };
    return (field >= 0 && field < 2) ? fieldNames[field] : nullptr;
}

int UpdateWeightsDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "number_of_weights") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "weights") == 0) return baseIndex + 1;
    return base ? base->findField(fieldName) : -1;
}

const char *UpdateWeightsDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "long",    // FIELD_number_of_weights
        "float",    // FIELD_weights
    };
    return (field >= 0 && field < 2) ? fieldTypeStrings[field] : nullptr;
}

const char **UpdateWeightsDescriptor::getFieldPropertyNames(int field) const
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

const char *UpdateWeightsDescriptor::getFieldProperty(int field, const char *propertyName) const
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

int UpdateWeightsDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        case FIELD_weights: return pp->getWeightsArraySize();
        default: return 0;
    }
}

void UpdateWeightsDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        case FIELD_weights: pp->setWeightsArraySize(size); break;
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'UpdateWeights'", field);
    }
}

const char *UpdateWeightsDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string UpdateWeightsDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        case FIELD_number_of_weights: return long2string(pp->getNumber_of_weights());
        case FIELD_weights: return double2string(pp->getWeights(i));
        default: return "";
    }
}

void UpdateWeightsDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        case FIELD_number_of_weights: pp->setNumber_of_weights(string2long(value)); break;
        case FIELD_weights: pp->setWeights(i,string2double(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'UpdateWeights'", field);
    }
}

omnetpp::cValue UpdateWeightsDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        case FIELD_number_of_weights: return (omnetpp::intval_t)(pp->getNumber_of_weights());
        case FIELD_weights: return (double)(pp->getWeights(i));
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'UpdateWeights' as cValue -- field index out of range?", field);
    }
}

void UpdateWeightsDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        case FIELD_number_of_weights: pp->setNumber_of_weights(omnetpp::checked_int_cast<long>(value.intValue())); break;
        case FIELD_weights: pp->setWeights(i,static_cast<float>(value.doubleValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'UpdateWeights'", field);
    }
}

const char *UpdateWeightsDescriptor::getFieldStructName(int field) const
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

omnetpp::any_ptr UpdateWeightsDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void UpdateWeightsDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    UpdateWeights *pp = omnetpp::fromAnyPtr<UpdateWeights>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'UpdateWeights'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

