// Clears the message: its six child messages, repeated list, presence bits and unknown fields.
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

struct UnknownField_140726950
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_140726950
{
    UnknownField_140726950* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_140726950
{
    UnknownFields_140726950* pFields;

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

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Child_140726950
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140726950 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned char aBlock18[9];              // 0x18

    void Clear()
    {
        memset(aBlock18, 0, sizeof(aBlock18));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_140726950
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140726950 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140748E70* pFirst;              // 0x18
    Child_140726950* pSecond;               // 0x20
    List_1407245B0 tList;                   // 0x28
    char pad38[0x8];                        // 0x38
    Message_14075C670* pFourth;             // 0x40
    Message_14075A140* pFifth;              // 0x48
    Message_14073D910* pSixth;              // 0x50
    Message_14073F9D0* pSeventh;            // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140726950
void Message_140726950::Clear()
{
    if (aHasBits[0] & 0x7B)
    {
        if (HasBit(0) && pFirst)
            ((Blizzard::Telemetry::Fenway::Client::UserData*)pFirst)->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(3) && pFourth)
            sub_000000014075C670(pFourth);
        if (HasBit(4) && pFifth)
            sub_000000014075A140(pFifth);
        if (HasBit(5) && pSixth)
            sub_000000014073D910(pSixth);
        if (HasBit(6) && pSeventh)
            sub_000000014073F9D0(pSeventh);
    }
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
