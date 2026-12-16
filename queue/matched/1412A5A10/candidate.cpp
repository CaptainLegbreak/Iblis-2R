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
    UnknownField* pData;        // 0x00
    unsigned long long nSize;   // 0x08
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
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

void sub_0000000140AAA880(void* pObject);   // 0x0000000140AAA880

struct Message_1412A5A10
{
    void* pVtable;                           // 0x00
    char aRepeated08[0x28];                  // 0x08
    UnknownFieldSet tUnknown;            // 0x30
    unsigned int nHasBits;                   // 0x38
    int nCachedSize;                         // 0x3C
    ProtoString_1413B9650* pName;            // 0x40
    long long n48;                           // 0x48

    void Clear();
};

// 0x00000001412A5A10
void Message_1412A5A10::Clear()
{
    sub_0000000140AAA880(aRepeated08);
    if (nHasBits & 3)
    {
        if ((nHasBits & 1) != 0)
        {
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
        n48 = 0;
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
