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

struct UnknownField_1411E75E0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_1411E75E0
{
    UnknownField_1411E75E0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411E75E0
{
    UnknownFields_1411E75E0* pFields;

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

struct Message_140A1ED50;
void Clear(Message_140A1ED50* pMessage);   // 0x0000000140A1ED50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Child_1411E75E0
{
    void* pVtbl;
    UnknownFieldSet_1411E75E0 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140A1ED50* pField0;
    unsigned long long nValue1;

    void Clear()
    {
        if (nHasBits & 0x3)
        {
            if (((nHasBits >> 0) & 1) && pField0)
                ::Clear(pField0);
            nValue1 = 0;
        }
        memset(&nHasBits, 0, sizeof(nHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411E75E0
{
    void* pVtbl;
    UnknownFieldSet_1411E75E0 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Child_1411E75E0* pField0;
    unsigned int aValues[3];

    void Clear();
};

// 0x00000001411E75E0
void Message_1411E75E0::Clear()
{
    if (nHasBits & 0xF)
    {
        memset(aValues, 0, sizeof(aValues));
        if (((nHasBits >> 0) & 1) && pField0)
            pField0->Clear();
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
