// Clears the message: its child messages when set, its repeated field, its presence bits and its unknown fields.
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


struct UnknownField_140730440
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_140730440
{
    UnknownField_140730440* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_140730440
{
    UnknownFields_140730440* pFields;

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

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_140748E70;
void sub_0000000140748E70(Message_140748E70* pThis);   // 0x0000000140748E70
struct Message_14075C670;
void sub_000000014075C670(Message_14075C670* pThis);   // 0x000000014075C670
struct Message_14075A140;
void sub_000000014075A140(Message_14075A140* pThis);   // 0x000000014075A140
struct Message_14073D910;
void sub_000000014073D910(Message_14073D910* pThis);   // 0x000000014073D910
struct Message_14073F9D0;
void sub_000000014073F9D0(Message_14073F9D0* pThis);   // 0x000000014073F9D0
struct Message_14075F000;
void sub_000000014075F000(Message_14075F000* pThis);   // 0x000000014075F000

struct Child_140730440
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140730440 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nFirst;              // 0x18
    unsigned long long nSecond;             // 0x20
    bool bThird;                            // 0x28

    void Clear()
    {
        memset(&nFirst, 0, reinterpret_cast<char*>(&bThird) - reinterpret_cast<char*>(&nFirst) + sizeof(bThird));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_140730440
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140730440 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140748E70* pFirst;              // 0x18
    Child_140730440* pSecond;               // 0x20
    List_1407245B0 tList;                   // 0x28
    Message_14075C670* pFourth;             // 0x40
    Message_14075A140* pFifth;              // 0x48
    Message_14073D910* pSixth;              // 0x50
    Message_14073F9D0* pSeventh;            // 0x58
    Message_14075F000* pEighth;             // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140730440
void Message_140730440::Clear()
{
    if (aHasBits[0] & 0xFB)
    {
        if (HasBit(0) && pFirst)
            sub_0000000140748E70(pFirst);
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
        if (HasBit(7) && pEighth)
            sub_000000014075F000(pEighth);
    }
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
