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

struct MessageLite_1412542A0
{
    virtual ~MessageLite_1412542A0();
    virtual const char* GetTypeName() const;
    virtual MessageLite_1412542A0* New() const;
    virtual void Clear();
};

struct Message_1411775B0
{
    void Clear();   // 0x00000001411775B0
};

struct Message_1412542A0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    MessageLite_1412542A0** ppElements;
    int nSize;
    int nAllocatedSize;
    int nCapacity;
    Message_1411775B0* pField1;
    bool bFlag;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412542A0
void Message_1412542A0::Clear()
{
    if (nHasBits & 0x6)
    {
        if (HasBit(1) && pField1)
            pField1->Clear();
        bFlag = false;
    }
    for (int i = 0; i < nSize; i++)
        ppElements[i]->Clear();
    nSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
