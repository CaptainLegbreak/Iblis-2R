// Clears the message: its two child messages, presence bits and unknown fields.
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

struct UnknownField_14071E300
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14071E300
{
    UnknownField_14071E300* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14071E300
{
    UnknownFields_14071E300* pFields;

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

struct Child_14071E300
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14071E300 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pStr18;          // 0x18
    ProtoString_1413B9650* pStr20;          // 0x20
    ProtoString_1413B9650* pStr28;          // 0x28
    unsigned char bFlag30;                  // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x0F)
        {
            auto* pEmpty = g_0000000141DEAF58;
            if (HasBit(0) && pStr18 != pEmpty)
                pStr18->Clear();
            if (HasBit(1) && pStr20 != pEmpty)
                pStr20->Clear();
            if (HasBit(2) && pStr28 != pEmpty)
                pStr28->Clear();
            bFlag30 = 0;
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14071E300
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14071E300 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140748E70* pFirst;              // 0x18
    Child_14071E300* pSecond;               // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014071E300
void Message_14071E300::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pFirst)
            sub_0000000140748E70(pFirst);
        if (HasBit(1) && pSecond)
            pSecond->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
