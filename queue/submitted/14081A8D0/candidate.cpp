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

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries keep rcx's home slot.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct UnknownField
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields
{
    UnknownField* pData;
    unsigned long long nSize;
};

struct UnknownFieldSet
{
    UnknownFields* pFields;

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

struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_14081A8D0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    ProtoString_1413B9650* pName;
    bool bValue;

    void Clear();
};

// 0x000000014081A8D0
void Message_14081A8D0::Clear()
{
    if (aHasBits[0] & 3)
    {
        if ((aHasBits[0] & 1) && pName != g_0000000141DEAF58)
            pName->Clear();
        bValue = false;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
