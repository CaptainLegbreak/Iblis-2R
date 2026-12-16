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

struct Item_1411E3D10
{
    virtual void Destroy(int nFlags);
    virtual void Slot08();
    virtual void Slot10();
    virtual void Clear();
};

struct Message_1411E3D10
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    int nHasBits;
    int nCachedSize;
    Item_1411E3D10** ppItems;
    int nCount;
    int nAllocated;
    int nCapacity;
    unsigned long long nValue;

    void Clear();
};

// 0x00000001411E3D10
void Message_1411E3D10::Clear()
{
    nValue = 0;
    for (int i = 0; i < nCount; ++i)
        ppItems[i]->Clear();
    nCount = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
