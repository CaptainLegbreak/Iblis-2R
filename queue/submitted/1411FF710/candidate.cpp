// Ported by tools/clone_port.py from the verified 0x0000000141214DB0 (Message_141214DB0::Clear): the same code once relocations are masked.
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

    void sub_00000001411FF710()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void sub_00000001411FF710()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_140754770
{
    void Clear();   // 0x0000000140754770
};

struct Message_141203200
{
    void sub_0000000141203200();   // 0x0000000141203200
};

struct Message_141214DB0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140754770* pField0;
    Message_141203200* pField1;
    ProtoString_1413B9650* pField2;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void sub_00000001411FF710();
};

// 0x00000001411FF710
void Message_141214DB0::sub_00000001411FF710()
{
    if (nHasBits & 0x7)
    {
        if (HasBit(0) && pField0)
            pField0->Clear();
        if (HasBit(1) && pField1)
            pField1->sub_0000000141203200();
        if (HasBit(2) && pField2 != g_0000000141DEAF58)
            pField2->sub_00000001411FF710();
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.sub_00000001411FF710();
}
