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

struct UnknownField_14126BF80
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14126BF80
{
    UnknownField_14126BF80* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14126BF80
{
    UnknownFields_14126BF80* pFields;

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

struct Message_140A98A80;
void Clear(Message_140A98A80* pMessage);   // 0x0000000140A98A80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Child_14126BF80
{
    void* pVtbl;
    UnknownFieldSet_14126BF80 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140A98A80* pField0;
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

struct Message_14126BF80
{
    void* pVtbl;
    UnknownFieldSet_14126BF80 tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Child_14126BF80* pField0;
    unsigned int aValues[3];

    void Clear();
};

// 0x000000014126BF80
void Message_14126BF80::Clear()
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
