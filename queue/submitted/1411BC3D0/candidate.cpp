// Ported by tools/clone_port.py from the verified 0x0000000141251750 (Message_141251750::Clear): the same code once relocations are masked.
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

    void sub_00000001411BC3D0()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct SubA_141251750;
struct SubB_141251750;
void Clear(SubA_141251750* pMessage);   // 0x0000000140752410
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_00000001412A1100(SubB_141251750* pMessage);   // 0x00000001412A1100

struct Message_141251750
{
    void* pVtable;                           // 0x00
    UnknownFieldSet tUnknown;                // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_141251750* pA;                      // 0x18
    SubB_141251750* pB;                      // 0x20

    void sub_00000001411BC3D0();
};

// 0x00000001411BC3D0
void Message_141251750::sub_00000001411BC3D0()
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
                sub_00000001412A1100(pB);
        }
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.sub_00000001411BC3D0();
}
