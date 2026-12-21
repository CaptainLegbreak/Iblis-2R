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

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Message_14119DE30
{
    void* pVtbl;                // 0x00
    UnknownFieldSet tUnknown;   // 0x08
    int nHasBits;               // 0x10
    int nCachedSize;            // 0x14
    Message_140752410* pChild;   // 0x18
    void* pElements;            // 0x20
    int nCount;                 // 0x28

    void Clear();
};

// 0x000000014119DE30
void Message_14119DE30::Clear()
{
    if ((nHasBits & 1) && pChild)
        pChild->Clear();
    nCount = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
