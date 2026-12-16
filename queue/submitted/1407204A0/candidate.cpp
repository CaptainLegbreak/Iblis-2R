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

struct SubMessage_1407204A0;
void sub_0000000140748E70(SubMessage_1407204A0* pMessage);   // 0x0000000140748E70

struct Message_1407204A0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    SubMessage_1407204A0* pSub;
    long long nField20;
    long long nField28;
    long long nField30;
    int nField38;

    void Clear();
};

// 0x00000001407204A0
void Message_1407204A0::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        memset(&nField20, 0, (char*)&nField38 - (char*)&nField20 + sizeof(nField38));
        if (aHasBits[0] & 1)
        {
            if (pSub)
                sub_0000000140748E70(pSub);
        }
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
