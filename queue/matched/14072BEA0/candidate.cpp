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

struct Message_14073F9D0;
void sub_000000014073F9D0(Message_14073F9D0* pThis);   // 0x000000014073F9D0

struct Message_14074FF40;
void sub_000000014074FF40(Message_14074FF40* pThis);   // 0x000000014074FF40

struct Message_1407564D0;
void sub_00000001407564D0(Message_1407564D0* pThis);   // 0x00000001407564D0

struct Message_140754770;
void sub_0000000140754770(Message_140754770* pThis);   // 0x0000000140754770

struct Message_14072BEA0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    Message_14073F9D0* pField0;
    Message_14074FF40* pField1;
    Message_1407564D0* pField2;
    Message_140754770* pField3;
    unsigned long long nValue;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014072BEA0
void Message_14072BEA0::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        if (HasBit(0) && pField0)
            sub_000000014073F9D0(pField0);
        if (HasBit(1) && pField1)
            sub_000000014074FF40(pField1);
        if (HasBit(2) && pField2)
            sub_00000001407564D0(pField2);
        if (HasBit(3) && pField3)
            sub_0000000140754770(pField3);
        nValue = 0;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
