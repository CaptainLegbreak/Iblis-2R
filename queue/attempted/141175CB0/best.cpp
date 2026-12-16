// Computes the serialized size of the message with an optional uint32 field and an optional uint64 field, caching it.

// The 64-bit varint size (middleware), defined here as LTCG saw it: callers keep values in r8/r9 across it.
static __declspec(noinline) unsigned int VarintSize64(unsigned long long nValue);

// 0x0000000140A6BCC0
static unsigned int VarintSize64(unsigned long long nValue)
{
    if (nValue < (1ULL << 35))
    {
        if (nValue < (1ULL << 7)) return 1;
        if (nValue < (1ULL << 14)) return 2;
        if (nValue < (1ULL << 21)) return 3;
        return nValue < (1ULL << 28) ? 4 : 5;
    }
    if (nValue < (1ULL << 42)) return 6;
    if (nValue < (1ULL << 49)) return 7;
    if (nValue < (1ULL << 56)) return 8;
    return nValue < (1ULL << 63) ? 9 : 10;
}

inline int VarintSize32(unsigned int nValue)
{
    if (nValue < (1u << 7))
        return 1;
    if (nValue < (1u << 14))
        return 2;
    if (nValue < (1u << 21))
        return 3;
    return nValue < (1u << 28) ? 4 : 5;
}

struct UnknownFieldSet;

struct ProtoString
{
    const char* pData;
    int nSize;
};

struct UnknownField
{
    enum Type
    {
        TYPE_VARINT,
        TYPE_FIXED32,
        TYPE_FIXED64,
        TYPE_LENGTH_DELIMITED,
        TYPE_GROUP,
    };

    int number() const { return number_; }
    Type type() const { return static_cast<Type>(type_); }
    unsigned long long varint() const { return varint_; }
    const ProtoString& length_delimited() const { return *length_delimited_; }
    const UnknownFieldSet& group() const { return *group_; }

    unsigned int number_;                   // 0x00
    unsigned int type_;                     // 0x04
    union
    {
        unsigned long long varint_;
        unsigned int fixed32_;
        unsigned long long fixed64_;
        ProtoString* length_delimited_;
        UnknownFieldSet* group_;
    };
};

struct UnknownFields
{
    UnknownField* pFields;
    void* p8;
};

// protobuf's UnknownFieldSet as this build lays it out (middleware), with the out-of-line field_count.
struct UnknownFieldSet
{
    UnknownFields* fields_;

    const UnknownField& field(int nIndex) const
    {
        return fields_->pFields[nIndex];
    }
};

// UnknownFieldSet::field_count (middleware), out of line in the original.
static __declspec(noinline) int field_count(const UnknownFieldSet* pSet);

// 0x0000000140A6C3E0
static int field_count(const UnknownFieldSet* pSet)
{
    if (!pSet->fields_)
        return 0;
    return *(int*)&pSet->fields_->p8;
}

static __declspec(noinline) int ComputeUnknownFieldsSize(const UnknownFieldSet& unknown_fields);

// protobuf's WireFormat::ComputeUnknownFieldsSize (middleware), defined here as LTCG saw it.
// 0x0000000140A6CFB0
static int ComputeUnknownFieldsSize(const UnknownFieldSet& unknown_fields)
{
    int nSize = 0;
    for (int i = 0; i < field_count(&unknown_fields); i++)
    {
        const UnknownField& tField = unknown_fields.field(i);
        switch (tField.type())
        {
        case UnknownField::TYPE_VARINT:
            nSize += VarintSize32(tField.number() << 3);
            nSize += VarintSize64(tField.varint());
            break;
        case UnknownField::TYPE_FIXED32:
            nSize += VarintSize32((tField.number() << 3) | 5);
            nSize += 4;
            break;
        case UnknownField::TYPE_FIXED64:
            nSize += VarintSize32((tField.number() << 3) | 1);
            nSize += 8;
            break;
        case UnknownField::TYPE_LENGTH_DELIMITED:
            nSize += VarintSize32((tField.number() << 3) | 2);
            nSize += VarintSize32(tField.length_delimited().nSize);
            nSize += tField.length_delimited().nSize;
            break;
        case UnknownField::TYPE_GROUP:
            nSize += VarintSize32((tField.number() << 3) | 3);
            nSize += ComputeUnknownFieldsSize(tField.group());
            nSize += VarintSize32((tField.number() << 3) | 4);
            break;
        }
    }
    return nSize;
}

struct Message_141175CB0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet tUnknownFields;         // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nSecond;             // 0x18
    unsigned int nFirst;                    // 0x20
};

// 0x0000000141175CB0
int sub_0000000141175CB0(Message_141175CB0* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->nHasBits & 1)
            nTotal += 1 + VarintSize32(pThis->nFirst);
        if ((unsigned char)(pThis->nHasBits >> 1) & 1)
            nTotal += 1 + VarintSize64(pThis->nSecond);
    }
    if (pThis->tUnknownFields.fields_ && pThis->tUnknownFields.fields_->p8)
        nTotal += ComputeUnknownFieldsSize(pThis->tUnknownFields);
    pThis->nCachedSize = nTotal;
    return nTotal;
}
