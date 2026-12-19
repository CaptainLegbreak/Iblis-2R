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

struct UnknownField_14073F9D0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14073F9D0
{
    UnknownField_14073F9D0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14073F9D0
{
    UnknownFields_14073F9D0* pFields;

    void ClearFallback()
    {
        GOOGLE_DCHECK(pFields != 0);
        for (int i = 0; i < pFields->nSize; i++)
            pFields->pData[i].Delete();
        pFields->nSize = 0;
    }

    void ClearFallbackReload(ProtoString_1413B9650*& pEmpty)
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

    void Clear()
    {
        if (pFields != 0)
            ClearFallback();
    }

    void ClearReload(ProtoString_1413B9650*& pEmpty)
    {
        if (pFields != 0)
            ClearFallbackReload(pEmpty);
    }
};

struct Child_14073F9D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14073F9D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    int nValue20;                           // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear(ProtoString_1413B9650*& pEmpty)
    {
        if (aHasBits[0] & 3)
        {
            nValue20 = 0;
            if (HasBit(1) && pName != pEmpty)
                pName->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.ClearReload(pEmpty);
    }
};

struct Message_14073F9D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14073F9D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName1;          // 0x18
    ProtoString_1413B9650* pName2;          // 0x20
    unsigned long long nValue28;            // 0x28
    ProtoString_1413B9650* pName3;          // 0x30
    Child_14073F9D0* pChild;                // 0x38
    unsigned long long nValue40;            // 0x40
    ProtoString_1413B9650* pName4;          // 0x48
    unsigned long long nValue50;            // 0x50

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014073F9D0
void Message_14073F9D0::Clear()
{
    auto* pEmpty = g_0000000141DEAF58;
    if (aHasBits[0] & 0xFF)
    {
        memset(&nValue28, 0, sizeof(nValue28));
        if (HasBit(0) && pName1 != pEmpty)
            pName1->Clear();
        if (HasBit(1) && pName2 != pEmpty)
            pName2->Clear();
        if (HasBit(6) && pName3 != pEmpty)
            pName3->Clear();
    }
    if (aHasBits[0] & 0x3F00)
    {
        memset(&nValue40, 0, sizeof(nValue40));
        memset(&nValue50, 0, sizeof(nValue50));
        if (HasBit(8) && pChild)
            pChild->Clear(pEmpty);
        if (HasBit(12) && pName4 != pEmpty)
            pName4->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
