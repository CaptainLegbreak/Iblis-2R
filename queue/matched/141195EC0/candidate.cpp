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

struct UnknownField_141195EC0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_141195EC0
{
    UnknownField_141195EC0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141195EC0
{
    UnknownFields_141195EC0* pFields;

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

struct Message_1406E2710
{
    void Clear();   // 0x00000001406E2710
};

struct Message_1410F52F0
{
    void Clear();   // 0x00000001410F52F0
};

struct Child_141195EC0
{
    void* pVtbl;
    UnknownFieldSet_141195EC0 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_1410F52F0* pField0;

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

struct Message_141195EC0
{
    void* pVtbl;
    UnknownFieldSet_141195EC0 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_1406E2710* pField0;
    Child_141195EC0* pField1;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141195EC0
void Message_141195EC0::Clear()
{
    if (nHasBits & 0x3)
    {
        if (HasBit(0) && pField0)
            pField0->Clear();
        if (HasBit(1) && pField1)
            pField1->Clear();
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
