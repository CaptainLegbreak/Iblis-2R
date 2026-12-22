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

struct UnknownField_14117B360
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14117B360
{
    UnknownField_14117B360* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14117B360
{
    UnknownFields_14117B360* pFields;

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

struct Message_141179810;
void sub_0000000141179810(Message_141179810* pMessage);   // 0x0000000141179810

struct Message_141179E30;
void sub_0000000141179E30(Message_141179E30* pMessage);   // 0x0000000141179E30

struct Message_1411788A0;
void sub_00000001411788A0(Message_1411788A0* pMessage);   // 0x00000001411788A0

struct Message_14117AAC0;
void sub_000000014117AAC0(Message_14117AAC0* pMessage);   // 0x000000014117AAC0

struct Message_14117B360
{
    void* pVtbl;
    UnknownFieldSet_14117B360 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    unsigned long long nValue0;
    Message_141179810* pField1;
    Message_141179E30* pField2;
    Message_1411788A0* pField3;
    Message_14117AAC0* pField4;
    Message_141179810* pField5;
    unsigned long long nValue6;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014117B360
void Message_14117B360::Clear()
{
    if (nHasBits & 0x7F)
    {
        nValue0 = 0;
        if (HasBit(1) && pField1)
            sub_0000000141179810(pField1);
        if (HasBit(2) && pField2)
            sub_0000000141179E30(pField2);
        if (HasBit(3) && pField3)
            sub_00000001411788A0(pField3);
        if (HasBit(4) && pField4)
            sub_000000014117AAC0(pField4);
        if (HasBit(5) && pField5)
            sub_0000000141179810(pField5);
        nValue6 = 0;
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
