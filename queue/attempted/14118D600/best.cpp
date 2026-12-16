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

struct Message_140D69D40;
void sub_0000000140D69D40(Message_140D69D40* pMessage);   // 0x0000000140D69D40

struct Message_14118D600
{
    void* pVtbl;                // 0x00
    UnknownFieldSet tUnknown;   // 0x08
    unsigned int nHasBits;      // 0x10
    int nCachedSize;            // 0x14
    Message_140D69D40* pFirst;      // 0x18
    Message_140D69D40* pSecond;     // 0x20

    void Clear();
};

// 0x000000014118D600
void Message_14118D600::Clear()
{
    if (nHasBits & 3)
    {
        if ((nHasBits & 1) && pFirst)
            sub_0000000140D69D40(pFirst);
        const bool bHasSecond = ((nHasBits >> 1) & 1) != 0;
        if (bHasSecond && pSecond)
            sub_0000000140D69D40(pSecond);
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
