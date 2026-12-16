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

struct Message_1411A9720;
void sub_00000001411A9720(Message_1411A9720* pThis);   // 0x00000001411A9720

struct Message_1411A6AE0;
void sub_00000001411A6AE0(Message_1411A6AE0* pThis);   // 0x00000001411A6AE0

struct Message_1411A84E0;
void sub_00000001411A84E0(Message_1411A84E0* pThis);   // 0x00000001411A84E0

struct Message_1411AA1C0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    unsigned long long nValue;
    Message_1411A9720* pField1;
    Message_1411A9720* pField2;
    Message_1411A6AE0* pField3;
    Message_1411A84E0* pField4;
    unsigned long long aValues[2];

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411AA1C0
void Message_1411AA1C0::Clear()
{
    if (aHasBits[0] & 0x7F)
    {
        memset(aValues, 0, sizeof(aValues));
        nValue = 0;
        if (HasBit(1) && pField1)
            sub_00000001411A9720(pField1);
        if (HasBit(2) && pField2)
            sub_00000001411A9720(pField2);
        if (HasBit(3) && pField3)
            sub_00000001411A6AE0(pField3);
        if (HasBit(4) && pField4)
            sub_00000001411A84E0(pField4);
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
