// Ported by tools/clone_port.py from the verified 0x00000001411A9FB0 (sub_00000001411A9FB0): the same code once relocations are masked.
// Writes the message as length-prefixed field 1: tag, cached size, its repeated sub-message field 1, then any unknown fields.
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

struct Sub_1411A9FB0;

struct Node_1411A9FB0
{
    void* p0;
    void* p8;
};

struct Metadata_1411A9FB0
{
    Node_1411A9FB0* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x00000001409F2F90
};

struct RepeatedPtrFieldBase
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocatedSize;  // 0x0C
    int nTotalSize;      // 0x10

    int size() const
    {
        return nSize;
    }

    template <typename T>
    const T& Get(int nIndex) const
    {
        GOOGLE_DCHECK((nIndex) >= (0));
        GOOGLE_DCHECK((nIndex) < (size()));
        return *static_cast<T*>(ppElements[nIndex]);
    }
};

template <typename T>
struct RepeatedPtrField : RepeatedPtrFieldBase
{
    const T& Get(int nIndex) const
    {
        return RepeatedPtrFieldBase::Get<T>(nIndex);
    }
};

unsigned char* sub_00000001411578D0(int nField, const Sub_1411A9FB0& tMessage, unsigned char* pTarget);   // 0x00000001411578D0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// The varint fallback (middleware), defined here as LTCG saw it: callers keep values in r8-r10 across it.
static __declspec(noinline) unsigned char* sub_00000001409F1CA0(unsigned int nValue, unsigned char* pTarget)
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
    return sub_00000001409F1CA0(nValue, pTarget);
}

struct Message_1411A9FB0
{
    void* pVtbl;
    Metadata_1411A9FB0 tMetadata;              // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    RepeatedPtrField<Sub_1411A9FB0> tItems;    // 0x18

    const Metadata_1411A9FB0& unknown_fields() const
    {
        return tMetadata;
    }

    int GetCachedSize() const
    {
        return nCachedSize;
    }

    int items_size() const
    {
        return tItems.size();
    }

    const Sub_1411A9FB0& items(int nIndex) const
    {
        return tItems.Get(nIndex);
    }

    unsigned char* Serialize(unsigned char* pTarget) const
    {
        for (int i = 0; i < items_size(); i++)
            pTarget = sub_00000001411578D0(1, items(i), pTarget);
        if (unknown_fields().HasFields())
            return unknown_fields().Get(pTarget);
        return pTarget;
    }
};

// 0x00000001411DD010
unsigned char* sub_00000001411DD010(int nField, const Message_1411A9FB0& tMessage, unsigned char* pTarget)
{
    *pTarget++ = 0x0A;
    pTarget = WriteVarint32ToArray(tMessage.GetCachedSize(), pTarget);
    return tMessage.Serialize(pTarget);
}
