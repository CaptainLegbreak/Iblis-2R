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
    UnknownField* pData;                     // 0x00
    unsigned long long nSize;                // 0x08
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

struct Message_14128FB10
{
    void* pVtable;                           // 0x00
    UnknownFieldSet tUnknown;                // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    int n18;                                 // 0x18
    bool b1C;                                // 0x1C
    bool b1D;                                // 0x1D
    bool b1E;                                // 0x1E
    ProtoString_1413B9650* pName;            // 0x20

    void Clear();
};

// 0x000000014128FB10
void Message_14128FB10::Clear()
{
    if (nHasBits & 0x1f)
    {
        memset(&b1C, 0, reinterpret_cast<char*>(&b1E) - reinterpret_cast<char*>(&b1C) + sizeof(b1E));
        n18 = 1;
        const bool bHasName = ((nHasBits >> 4) & 1) != 0;
        if (bHasName)
        {
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
