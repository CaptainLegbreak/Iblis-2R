// Ported by tools/clone_port.py from the verified 0x00000001411B9C10 (Message_1411B9C10::Clear): the same code once relocations are masked.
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

    void sub_00000001412052E0()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void sub_00000001412052E0()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_140754770;
void Clear(Message_140754770* pMessage);   // 0x0000000140754770
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Message_1411B9C10
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140754770* pSub;
    ProtoString_1413B9650* pName;

    static bool HasBit(unsigned int nBits, int nBit)
    {
        return (nBits >> nBit) & 1;
    }

    void sub_00000001412052E0();
};

// 0x00000001412052E0
void Message_1411B9C10::sub_00000001412052E0()
{
    if (nHasBits & 3)
    {
        if ((nHasBits & 1) && pSub)
            Clear(pSub);
        if (HasBit(nHasBits, 1) && pName != g_0000000141DEAF58)
            pName->sub_00000001412052E0();
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.sub_00000001412052E0();
}
