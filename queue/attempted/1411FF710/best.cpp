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

struct UnknownField_1411FF710
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411FF710
{
    UnknownField_1411FF710* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411FF710
{
    UnknownFields_1411FF710* pFields;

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

struct Message_1411775B0;
struct Message_140754770
{
    void Message_140754770::Clear();   // 0x0000000140754770
};
struct Message_1412A0B70;
void sub_0000000141203200(Message_1412A0B70* pMessage);   // 0x0000000141203200

struct Message_1411FF710
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411FF710 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1411775B0* pChild0;
    Message_1412A0B70* pChild1;
    ProtoString_1413B9650* pString2;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411FF710
void Message_1411FF710::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0) && pChild0)
            ((Message_140754770*)(pChild0))->Clear();
        if (HasBit(1) && pChild1)
            sub_0000000141203200(pChild1);
        if (HasBit(2) && pString2 != g_0000000141DEAF58)
            pString2->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
