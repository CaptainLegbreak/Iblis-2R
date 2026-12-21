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

struct UnknownField_1411E3250
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411E3250
{
    UnknownField_1411E3250* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411E3250
{
    UnknownFields_1411E3250* pFields;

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

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Message_14073EF30
{
    void Clear();   // 0x000000014073EF30
};

struct Child_1411E3250
{
    void* pVtbl;
    UnknownFieldSet_1411E3250 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_14073EF30* pField0;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear()
    {
        if (nHasBits & 0x1)
        {
            if (HasBit(0) && pField0)
                pField0->Clear();
        }
        memset(&nHasBits, 0, sizeof(nHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411E3250
{
    void* pVtbl;
    UnknownFieldSet_1411E3250 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140752410* pField0;
    Child_1411E3250* pField1;
    unsigned long long nValue2;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411E3250
void Message_1411E3250::Clear()
{
    if (nHasBits & 0x7)
    {
        if (HasBit(0) && pField0)
            pField0->Clear();
        if (HasBit(1) && pField1)
            pField1->Clear();
        nValue2 = 0;
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
