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

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownField_1411CE650
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411CE650
{
    UnknownField_1411CE650* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411CE650
{
    UnknownFields_1411CE650* pFields;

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

struct Child_1411CE650
{
    void* pVtbl;
    UnknownFieldSet_1411CE650 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    ProtoString_1413B9650* pField0;
    unsigned int aValues[4];

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear()
    {
        if (nHasBits & 0xF)
        {
            memset(aValues, 0, sizeof(aValues));
            if (HasBit(1) && pField0 != g_0000000141DEAF58)
                pField0->Clear();
        }
        memset(&nHasBits, 0, sizeof(nHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411CE650
{
    void* pVtbl;
    UnknownFieldSet_1411CE650 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Child_1411CE650* pField0;

    void Clear();
};

// 0x00000001411CE650
void Message_1411CE650::Clear()
{
    if ((nHasBits & 1) && pField0)
        pField0->Clear();
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
