// Clears the message: its child messages (one two levels deep inlined), repeated list, presence bits and unknown fields.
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

struct UnknownField_140D722C0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_140D722C0
{
    UnknownField_140D722C0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_140D722C0
{
    UnknownFields_140D722C0* pFields;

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
void sub_0000000140748E70(Message_140748E70* pThis);   // 0x0000000140748E70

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

struct Grandchild_140D722C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140D722C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue18;            // 0x18
    ProtoString_1413B9650* pName;           // 0x20
    int nValue28;                           // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 7)
        {
            nValue28 = 0;
            nValue18 = 0;
            if (HasBit(2) && pName != g_0000000141DEAF58)
                pName->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child_140D722C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140D722C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Grandchild_140D722C0* pGrandchild;      // 0x18

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 1)
        {
            if (pGrandchild)
                pGrandchild->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_140D722C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140D722C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140748E70* pChild0;             // 0x18
    Child_140D722C0* pChild1;               // 0x20
    List_1407245B0 tList;                   // 0x28
    char pad38[0x8];                        // 0x38
    Message_14075C670* pChild3;             // 0x40
    Message_14075A140* pChild4;             // 0x48
    Message_14073D910* pChild5;             // 0x50
    Message_14073F9D0* pChild6;             // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140D722C0
void Message_140D722C0::Clear()
{
    if (aHasBits[0] & 0x7B)
    {
        if (HasBit(0) && pChild0)
            sub_0000000140748E70(pChild0);
        if (HasBit(1) && pChild1)
            pChild1->Clear();
        if (HasBit(3) && pChild3)
            sub_000000014075C670(pChild3);
        if (HasBit(4) && pChild4)
            sub_000000014075A140(pChild4);
        if (HasBit(5) && pChild5)
            sub_000000014073D910(pChild5);
        if (HasBit(6) && pChild6)
            sub_000000014073F9D0(pChild6);
    }
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
