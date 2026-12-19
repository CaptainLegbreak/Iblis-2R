// Ported by tools/clone_port.py from the verified 0x000000014126B540 (Message_14126B540::Clear): the same code once relocations are masked.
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

    void sub_0000000140D73D30()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct SubMessage_14119CD90;
void Clear(SubMessage_14119CD90* pMessage);   // 0x0000000140748E70
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Message_14126B540
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    SubMessage_14119CD90* pSub;
    long long nValue;

    void sub_0000000140D73D30();
};

// 0x0000000140D73D30
void Message_14126B540::sub_0000000140D73D30()
{
    if (aHasBits[0] & 3)
    {
        if ((aHasBits[0] & 1) && pSub)
            Clear(pSub);
        nValue = 0;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.sub_0000000140D73D30();
}
