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

struct UnknownField_1407461D0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1407461D0
{
    UnknownField_1407461D0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1407461D0
{
    UnknownFields_1407461D0* pFields;

    void ClearFallback()
    {
        GOOGLE_DCHECK(pFields != 0);
        for (int i = 0; i < pFields->nSize; i++)
            pFields->pData[i].Delete();
        pFields->nSize = 0;
    }

    void Clear()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct Message_140748E70;
void sub_0000000140748E70(Message_140748E70* pThis);   // 0x0000000140748E70

struct Message_14073F9D0;
void sub_000000014073F9D0(Message_14073F9D0* pThis);   // 0x000000014073F9D0

struct StringList_1407461D0
{
    ProtoString_1413B9650** ppStrings;   // 0x00
    int nCount;                          // 0x08
    int nAllocated;                      // 0x0C
    int nTotal;                          // 0x10

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppStrings[i]->Clear();
        nCount = 0;
    }
};

struct Child_1407461D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1407461D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    ProtoString_1413B9650* pSecond;         // 0x20
    unsigned long long nValue;              // 0x28
    StringList_1407461D0 tStrings;          // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 7)
        {
            auto* pEmpty = g_0000000141DEAF58;
            if (HasBit(0) && pFirst != pEmpty)
                pFirst->Clear();
            if (HasBit(1) && pSecond != pEmpty)
                pSecond->Clear();
            nValue = 0;
        }
        tStrings.Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1407461D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1407461D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140748E70* pFirst;              // 0x18
    Child_1407461D0* pSecond;               // 0x20
    Message_14073F9D0* pThird;              // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001407461D0
void Message_1407461D0::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0) && pFirst)
            sub_0000000140748E70(pFirst);
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pThird)
            sub_000000014073F9D0(pThird);
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
