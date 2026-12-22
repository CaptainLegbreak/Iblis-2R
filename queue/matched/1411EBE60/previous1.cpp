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

struct UnknownField_1411EBE60
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411EBE60
{
    UnknownField_1411EBE60* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411EBE60
{
    UnknownFields_1411EBE60* pFields;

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

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Message_14119CD90
{
    void Clear();   // 0x000000014119CD90
};

struct Message_1411A84E0
{
    void Clear();   // 0x00000001411A84E0
};

struct Child_1411EBE60
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EBE60 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_14119CD90* pSub18;           // 0x18
    Message_140752410* pSub20;           // 0x20
    Message_1411A84E0* pSub28;           // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 7)
        {
            if (HasBit(0) && pSub18)
                pSub18->Clear();
            if (HasBit(1) && pSub20)
                pSub20->Clear();
            if (HasBit(2) && pSub28)
                pSub28->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411EBE60
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EBE60 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140752410* pSub18;           // 0x18
    Child_1411EBE60* pChild20;              // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411EBE60
void Message_1411EBE60::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pSub18)
            pSub18->Clear();
        if (HasBit(1) && pChild20)
            pChild20->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
