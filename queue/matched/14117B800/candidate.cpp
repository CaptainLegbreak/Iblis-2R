// Ported by tools/clone_port.py from the verified 0x00000001411CCDB0 (Message_1411CCDB0::Clear): the same code once relocations are masked.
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
    void Delete();   // 0x0000000140A03A60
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

    void sub_000000014117B800()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct SubA_1411CCDB0;
struct SubB_1411CCDB0;
void Clear(SubA_1411CCDB0* pMessage);   // 0x00000001406E4A70
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_000000014117E9C0(SubB_1411CCDB0* pMessage);   // 0x000000014117E9C0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Message_1411CCDB0
{
    void* pVtable;                           // 0x00
    UnknownFieldSet tUnknown;                // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_1411CCDB0* pA;                      // 0x18
    SubB_1411CCDB0* pB;                      // 0x20

    void sub_000000014117B800();
};

// 0x000000014117B800
void Message_1411CCDB0::sub_000000014117B800()
{
    if (nHasBits & 3)
    {
        if ((nHasBits & 1) != 0)
        {
            if (pA)
                Clear(pA);
        }
        const bool bHasB = ((nHasBits >> 1) & 1) != 0;
        if (bHasB)
        {
            if (pB)
                sub_000000014117E9C0(pB);
        }
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.sub_000000014117B800();
}
