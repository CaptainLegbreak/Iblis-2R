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


struct UnknownField_140D79A20
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_140D79A20
{
    UnknownField_140D79A20* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_140D79A20
{
    UnknownFields_140D79A20* pFields;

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

struct Child_140D79A20
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140D79A20 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    ProtoString_1413B9650* pSecond;         // 0x20
    unsigned long long nThird;              // 0x28
    unsigned long long nFourth;             // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x1F)
        {
            auto* pEmpty = g_0000000141DEAF58;
            memset(&nThird, 0, reinterpret_cast<char*>(&nFourth) - reinterpret_cast<char*>(&nThird) + sizeof(nFourth));
            if (HasBit(1) && pFirst != pEmpty)
                pFirst->Clear();
            if (HasBit(2) && pSecond != pEmpty)
                pSecond->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_140D79A20
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140D79A20 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140748E70* pFirst;              // 0x18
    Child_140D79A20* pSecond;               // 0x20
    List_1407245B0 tList;                   // 0x28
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

// 0x0000000140D79A20
void Message_140D79A20::Clear()
{
    if (aHasBits[0] & 0x7B)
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
    }
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
