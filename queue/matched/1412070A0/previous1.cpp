// Clears the message: its scalar block, two inlined child messages, four strings, trailing field, presence bits and unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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

#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownField_1412070A0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412070A0
{
    UnknownField_1412070A0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412070A0
{
    UnknownFields_1412070A0* pFields;

    void ClearFallback()
    {
        GOOGLE_DCHECK(pFields != 0);
        for (int i = 0; i < pFields->nSize; i++)
            pFields->pData[i].Delete();
        pFields->nSize = 0;
    }

    void ClearFallback(ProtoString_1413B9650*& pEmpty)
    {
        GOOGLE_DCHECK(pFields != 0);
        int i = 0;
        if (i < pFields->nSize)
        {
            do
            {
                pFields->pData[i].Delete();
                i++;
            } while (i < pFields->nSize);
            pEmpty = g_0000000141DEAF58;
        }
        pFields->nSize = 0;
    }

    void Clear(ProtoString_1413B9650*& pEmpty)
    {
        if (pFields != 0)
            ClearFallback(pEmpty);
    }

    void Clear()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct Message_14123FC90;
void sub_000000014123FC90(Message_14123FC90* pThis);   // 0x000000014123FC90

struct Child0_1412070A0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412070A0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue18;            // 0x18
    Message_14123FC90* pChild;              // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 3)
        {
            nValue18 = 0;
            if (HasBit(1) && pChild)
                sub_000000014123FC90(pChild);
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child6_1412070A0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412070A0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    unsigned long long nValue20;            // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear(ProtoString_1413B9650*& pEmpty)
    {
        if (aHasBits[0] & 3)
        {
            if (HasBit(0) && pName != pEmpty)
                pName->Clear();
            nValue20 = 0;
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear(pEmpty);
    }
};

struct Message_1412070A0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412070A0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child0_1412070A0* pChild0;              // 0x18
    ProtoString_1413B9650* pStr1;           // 0x20
    ProtoString_1413B9650* pStr2;           // 0x28
    ProtoString_1413B9650* pStr3;           // 0x30
    unsigned long long nValue38;            // 0x38
    unsigned long long nValue40;            // 0x40
    Child6_1412070A0* pChild6;              // 0x48
    ProtoString_1413B9650* pStr7;           // 0x50
    unsigned long long nValue58;            // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412070A0
void Message_1412070A0::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        memset(&nValue38, 0, reinterpret_cast<char*>(&nValue40) - reinterpret_cast<char*>(&nValue38) + sizeof(nValue40));
        if (HasBit(0) && pChild0)
            pChild0->Clear();
        // non-original: LTCG hoists g_0000000141DEAF58 across string clears and reloads after UnknownField::Delete
        auto* pEmpty = g_0000000141DEAF58;
        if (HasBit(1) && pStr1 != pEmpty)
            pStr1->Clear();
        if (HasBit(2) && pStr2 != pEmpty)
            pStr2->Clear();
        if (HasBit(3) && pStr3 != pEmpty)
            pStr3->Clear();
        if (HasBit(6) && pChild6)
            pChild6->Clear(pEmpty);
        if (HasBit(7) && pStr7 != pEmpty)
            pStr7->Clear();
    }
    nValue58 = 0;
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
