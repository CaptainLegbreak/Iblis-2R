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
    UnknownField* pData;
    unsigned long long nSize;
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

struct SubMessage_14071F490;
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { 
struct UserData
{
    void Clear();   // 0x0000000140748E70
};
}}}}

struct Message_14071F490
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    SubMessage_14071F490* pSub;
    long long nField20;
    long long nField28;

    void Clear();
};

// 0x000000014071F490
void Message_14071F490::Clear()
{
    if (aHasBits[0] & 7)
    {
        memset(&nField20, 0, (char*)&nField28 - (char*)&nField20 + sizeof(nField28));
        if (aHasBits[0] & 1)
        {
            if (pSub)
                ((Blizzard::Telemetry::Fenway::Client::UserData*)pSub)->Clear();
        }
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
