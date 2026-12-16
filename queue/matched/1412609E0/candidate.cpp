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

struct UnknownField_1412609E0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412609E0
{
    UnknownField_1412609E0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412609E0
{
    UnknownFields_1412609E0* pFields;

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

struct Element_1412609E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct RepeatedPtrField_1412609E0
{
    Element_1412609E0** ppElements;
    int nSize;
    int nAllocated;

    void Clear()
    {
        for (int i = 0; i < nSize; ++i)
            ppElements[i]->Clear();
        nSize = 0;
    }
};

struct Child_1412609E0
{
    void* pVtbl;
    UnknownFieldSet_1412609E0 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    RepeatedPtrField_1412609E0 tItems;
    void* pValues;
    int nValues;

    void Clear()
    {
        nValues = 0;
        tItems.Clear();
        memset(&nHasBits, 0, sizeof(nHasBits));
        tUnknown.Clear();
    }
};

struct Message_1412609E0
{
    void* pVtbl;
    UnknownFieldSet_1412609E0 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Child_1412609E0* pField0;

    void Clear();
};

// 0x00000001412609E0
void Message_1412609E0::Clear()
{
    if ((nHasBits & 1) && pField0)
        pField0->Clear();
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}

