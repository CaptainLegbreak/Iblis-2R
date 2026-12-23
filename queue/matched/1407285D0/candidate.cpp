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

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_140748E70;
namespace Blizzard { namespace Telemetry { namespace Fenway { namespace Client { 
struct UserData
{
    void Clear();   // 0x0000000140748E70
};
}}}}

struct Message_14075C670;
void sub_000000014075C670(Message_14075C670* pThis);   // 0x000000014075C670

struct Message_14075A140;
void sub_000000014075A140(Message_14075A140* pThis);   // 0x000000014075A140

struct Message_14073D910;
void sub_000000014073D910(Message_14073D910* pThis);   // 0x000000014073D910

struct Message_14073F9D0;
void sub_000000014073F9D0(Message_14073F9D0* pThis);   // 0x000000014073F9D0

struct Message_1407285D0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140748E70* pField0;
    List_1407245B0 tList;
    int nCapacity;
    Message_14075C670* pField2;
    Message_14075A140* pField3;
    Message_14073D910* pField4;
    Message_14073F9D0* pField5;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001407285D0
void Message_1407285D0::Clear()
{
    if (nHasBits & 0x3D)
    {
        if (HasBit(0) && pField0)
            ((Blizzard::Telemetry::Fenway::Client::UserData*)pField0)->Clear();
        if (HasBit(2) && pField2)
            sub_000000014075C670(pField2);
        if (HasBit(3) && pField3)
            sub_000000014075A140(pField3);
        if (HasBit(4) && pField4)
            sub_000000014073D910(pField4);
        if (HasBit(5) && pField5)
            sub_000000014073F9D0(pField5);
    }
    sub_00000001407245B0(&tList);
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
