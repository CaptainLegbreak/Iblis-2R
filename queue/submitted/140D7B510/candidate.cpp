// Clears the message: its five child messages, scalar blocks, presence bits and unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// protobuf's release GOOGLE_DCHECK (stubs/common.h): its dead LogFinisher/LogMessage temporaries keep rcx's home slot.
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

#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct UnknownField_140D7B510
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_140D7B510
{
    UnknownField_140D7B510* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_140D7B510
{
    UnknownFields_140D7B510* pFields;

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

struct Message_14074D640;
void sub_000000014074D640(Message_14074D640* pThis);   // 0x000000014074D640

struct Message_140D7B510
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140D7B510 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_14073F9D0* pFirst;              // 0x18
    Message_14074FF40* pSecond;             // 0x20
    Message_1407564D0* pThird;              // 0x28
    Message_140754770* pFourth;             // 0x30
    Message_14074D640* pFifth;              // 0x38
    unsigned char aFlags40[3];              // 0x40
    unsigned char nPad43;                   // 0x43
    unsigned int aBlock44[9];               // 0x44
    unsigned int aBlock68[13];              // 0x68
    unsigned int aBlock9C[2];               // 0x9C

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140D7B510
void Message_140D7B510::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        memset(aFlags40, 0, sizeof(aFlags40));
        if (HasBit(0) && pFirst)
            sub_000000014073F9D0(pFirst);
        if (HasBit(1) && pSecond)
            sub_000000014074FF40(pSecond);
        if (HasBit(2) && pThird)
            sub_00000001407564D0(pThird);
        if (HasBit(3) && pFourth)
            sub_0000000140754770(pFourth);
        if (HasBit(4) && pFifth)
            sub_000000014074D640(pFifth);
    }
    if (aHasBits[0] & 0xFF00)
    {
        memset(aBlock44, 0, sizeof(aBlock44));
    }
    if (aHasBits[0] & 0xFF0000)
    {
        memset(aBlock68, 0, sizeof(aBlock68));
    }
    memset(aBlock9C, 0, sizeof(aBlock9C));
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
