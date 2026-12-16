// Clears the message: its string and child message when set, its presence bits and its unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// protobuf's release GOOGLE_DCHECK (stubs/common.h): its dead LogFinisher/LogMessage temporaries keep rcx's home slot.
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

struct UnknownField_1411EF1F0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411EF1F0
{
    UnknownField_1411EF1F0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411EF1F0
{
    UnknownFields_1411EF1F0* pFields;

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

struct Child_1411EF1F0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EF1F0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    ProtoString_1413B9650* pSecond;         // 0x20
    ProtoString_1413B9650* pThird;          // 0x28
    int nValue30;                           // 0x30
    int nValue34;                           // 0x34

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear(ProtoString_1413B9650* pEmpty)
    {
        if (aHasBits[0] & 0x1F)
        {
            memset(&nValue30, 0, (char*)&nValue34 - (char*)&nValue30 + sizeof(nValue34));
            if (HasBit(0))
            {
                if (pFirst != pEmpty)
                    pFirst->Clear();
            }
            if (HasBit(1))
            {
                if (pSecond != pEmpty)
                    pSecond->Clear();
            }
            if (HasBit(2))
            {
                if (pThird != pEmpty)
                    pThird->Clear();
            }
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411EF1F0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EF1F0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    Child_1411EF1F0* pChild;                // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411EF1F0
void Message_1411EF1F0::Clear()
{
    if (aHasBits[0] & 3)
    {
        auto* pEmpty = g_0000000141DEAF58;
        if (HasBit(0))
        {
            if (pName != pEmpty)
                pName->Clear();
        }
        if (HasBit(1) && pChild)
            pChild->Clear(pEmpty);
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
