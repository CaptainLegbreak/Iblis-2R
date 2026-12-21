struct Node_14118E480
{
    void* p0;
    void* p8;
};

struct Metadata_14118E480
{
    Node_14118E480* pNode;
    bool HasFields() const
    {
        return pNode && pNode->p8;
    }

    unsigned char* Get(unsigned char* pTarget) const;   // 0x0000000140A6CCA0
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
    if (nTag < (1 << 7))
    {
        pTarget[0] = static_cast<unsigned char>(nTag);
        return pTarget + 1;
    }
    else if (nTag < (1 << 14))
    {
        pTarget[0] = static_cast<unsigned char>(nTag | 0x80);
        pTarget[1] = static_cast<unsigned char>(nTag >> 7);
        return pTarget + 2;
    }
    return sub_0000000140A6B9B0(nTag, pTarget);
}

inline unsigned char* WriteLittleEndian32ToArray(unsigned int nValue, unsigned char* pTarget)
{
    pTarget[0] = static_cast<unsigned char>(nValue);
    pTarget[1] = static_cast<unsigned char>(nValue >> 8);
    pTarget[2] = static_cast<unsigned char>(nValue >> 16);
    pTarget[3] = static_cast<unsigned char>(nValue >> 24);
    return pTarget + sizeof(nValue);
}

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

struct Message_1411ACBE0;

struct RepeatedPtrFieldBase
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nTotalSize;      // 0x0C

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


static __declspec(noinline) unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget);

// 0x0000000140A6C720
static unsigned char* sub_0000000140A6C720(int nField, unsigned int nValue, unsigned char* pTarget)
// iblis: differs defined here as LTCG saw it: a field writer
{
    return WriteLittleEndian32ToArray(nValue, WriteTagToArray(static_cast<unsigned int>((nField << 3) | 5), pTarget));
}

struct IMessage;
unsigned char* sub_000000014118E480(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E480
unsigned char* sub_00000001411ACBE0(int nField, const Message_1411ACBE0& tMessage, unsigned char* pTarget);   // 0x00000001411ACBE0
struct String_140713C40;
struct sub_000000014122C650Res;
sub_000000014122C650Res* sub_0000000140713C40(int nField, void* pValue, sub_000000014122C650Res* pTarget);   // 0x0000000140713C40

struct Sub_1411ADB50
{
    void* pVtbl;
    Metadata_14118E480 tMetadata;                               // 0x08
    union { unsigned char nFirstByte; unsigned int nHasBits; }; // 0x10
    int nCachedSize;                                            // 0x14
    String_140713C40* pField1;                                  // 0x18
    RepeatedPtrField<Message_1411ACBE0> tField3;                // 0x20
    char aPad30[0x08];
    RepeatedPtrField<IMessage> tField6;                         // 0x38
    char aPad48[0x08];
    unsigned int nField2;                                       // 0x50

    bool HasBit(int nIndex) const
    {
        return (nHasBits >> nIndex) & 1;
    }

    unsigned char* Serialize(unsigned char* pTarget) const;
};

inline unsigned char* Sub_1411ADB50::Serialize(unsigned char* pTarget) const
{
    if (nFirstByte & 1)
        pTarget = (unsigned char*)sub_0000000140713C40(1, pField1, (sub_000000014122C650Res*)pTarget);
    if (HasBit(1))
        pTarget = sub_0000000140A6C720(2, nField2, pTarget);
    for (int i = 0; i < tField3.size(); i++)
        pTarget = sub_00000001411ACBE0(3, tField3.Get(i), pTarget);
    for (int i = 0; i < tField6.size(); i++)
        pTarget = sub_000000014118E480(6, const_cast<IMessage*>(&tField6.Get(i)), pTarget);
    if (tMetadata.HasFields())
        pTarget = tMetadata.Get(pTarget);
    return pTarget;
}

// WriteMessageNoVirtualToArray for field 110 with the sub-message's serializer inlined; LTCG folded the field number,
// so the first argument is never read.
// iblis: differs the original takes the field number here; every call passes 110
// 0x00000001411ADB50
unsigned char* sub_00000001411ADB50(int nUnusedField, IMessage* pMessage, unsigned char* pTarget)
{
    const Sub_1411ADB50* pSub = reinterpret_cast<const Sub_1411ADB50*>(pMessage);
    unsigned int nSize = pSub->nCachedSize;
    pTarget = WriteTagToArray(static_cast<unsigned int>((110 << 3) | 2), pTarget);
    pTarget = WriteVarint32ToArray(nSize, pTarget);
    return pSub->Serialize(pTarget);
}
