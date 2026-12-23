// Writes each flag of repeated bool field 1, field 2 when set, then any unknown fields.
struct LogMessage
{
    LogMessage(int nLevel, const char* szFile, int nLine);
    ~LogMessage();
    LogMessage& operator<<(const char* szText);
    char aData[0x30];
};

struct LogFinisher
{
    void operator=(LogMessage& tMessage);
};

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries still shape the frame.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40
// iblis: differs a field writer: it takes the field number, the value and the output position, and returns the new position

struct Node_141180610
{
    void* p0;
    void* p8;
};

struct Metadata_141180610
{
    Node_141180610* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
};

template <typename T>
struct RepeatedField
{
    T* pElements;   // 0x00
    int nSize;         // 0x08
    int nTotal;        // 0x0C

    int size() const
    {
        return nSize;
    }

    const T& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return pElements[nIndex];
    }
};

// The varint fallback (middleware), defined here as LTCG saw it: callers keep values in r8-r10 across it.
static __declspec(noinline) unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget)
{
    pTarget[0] = (unsigned char)(nValue | 0x80);
    if (nValue >= (1 << 7))
    {
        pTarget[1] = (unsigned char)((nValue >> 7) | 0x80);
        if (nValue >= (1 << 14))
        {
            pTarget[2] = (unsigned char)((nValue >> 14) | 0x80);
            if (nValue >= (1 << 21))
            {
                pTarget[3] = (unsigned char)((nValue >> 21) | 0x80);
                if (nValue >= (1 << 28))
                {
                    pTarget[4] = (unsigned char)(nValue >> 28);
                    return pTarget + 5;
                }
                pTarget[3] &= 0x7F;
                return pTarget + 4;
            }
            pTarget[2] &= 0x7F;
            return pTarget + 3;
        }
        pTarget[1] &= 0x7F;
        return pTarget + 2;
    }
    pTarget[0] &= 0x7F;
    return pTarget + 1;
}

inline unsigned char* WriteVarint32ToArray(unsigned int nValue, unsigned char* pTarget)
{
    if (nValue < 0x80)
    {
        *pTarget = (unsigned char)nValue;
        return pTarget + 1;
    }
    return sub_0000000140A6B9B0(nValue, pTarget);
}

inline unsigned char* WriteTagToArray(unsigned int nTag, unsigned char* pTarget)
{
    return WriteVarint32ToArray(nTag, pTarget);
}

inline unsigned char* WriteBoolNoTagToArray(bool bValue, unsigned char* pTarget)
{
    return WriteVarint32ToArray(bValue ? 1 : 0, pTarget);
}

inline unsigned char* WriteBoolToArray(bool bValue, unsigned char* pTarget)
{
    pTarget = WriteTagToArray(8, pTarget);
    return WriteBoolNoTagToArray(bValue, pTarget);
}

struct Message_141180610
{
    void* pVtbl;
    Metadata_141180610 tMetadata;        // 0x08
    unsigned int nHasBits;       // 0x10
    RepeatedField<bool> tFlags;        // 0x18
    unsigned long long nValue;   // 0x28

    const Metadata_141180610& unknown_fields() const
    {
        return tMetadata;
    }

    int flags_size() const
    {
        return tFlags.size();
    }

    bool flags(int nIndex) const
    {
        return tFlags.Get(nIndex);
    }

    bool HasValue() const
    {
        return ((nHasBits >> 1) & 1) != 0;
    }

    unsigned char* Serialize(unsigned char* pTarget);
};

// 0x0000000141180610
unsigned char* Message_141180610::Serialize(unsigned char* pTarget)
{
    for (int i = 0; i < flags_size(); i++)
        pTarget = WriteBoolToArray(flags(i), pTarget);
    if (HasValue())
        pTarget = sub_0000000140713C40(2, nValue, pTarget);
    if (unknown_fields().HasFields())
        return unknown_fields().Get(pTarget);
    return pTarget;
}
