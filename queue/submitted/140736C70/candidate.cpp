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

struct Item_1407245B0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();
};

struct List_1407245B0
{
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
};

struct Message_140748E70;
void sub_0000000140748E70(Message_140748E70* pThis);   // 0x0000000140748E70

struct Message_14073F9D0;
void sub_000000014073F9D0(Message_14073F9D0* pThis);   // 0x000000014073F9D0

struct Message_1407334B0;
void sub_00000001407334B0(Message_1407334B0* pThis);   // 0x00000001407334B0

struct Message_140736C70
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140748E70* pField0;
    Message_14073F9D0* pField1;
    List_1407245B0 tList;
    int nCapacity;
    Message_1407334B0* pField3;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140736C70
void Message_140736C70::Clear()
{
    if (nHasBits & 0xB)
    {
        if (HasBit(0) && pField0)
            sub_0000000140748E70(pField0);
        if (HasBit(1) && pField1)
            sub_000000014073F9D0(pField1);
        if (HasBit(3) && pField3)
            sub_00000001407334B0(pField3);
    }
    for (int i = 0; i < tList.nCount; ++i)
        tList.ppItems[i]->Reset();
    tList.nCount = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
