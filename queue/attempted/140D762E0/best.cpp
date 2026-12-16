// Clears the message: its two strings, thirteen child messages, repeated list, presence bits and unknown fields.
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

struct UnknownField_140D762E0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_140D762E0
{
    UnknownField_140D762E0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_140D762E0
{
    UnknownFields_140D762E0* pFields;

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

struct Message_14073D910;
void sub_000000014073D910(Message_14073D910* pThis);   // 0x000000014073D910

struct Message_14073F9D0;
void sub_000000014073F9D0(Message_14073F9D0* pThis);   // 0x000000014073F9D0

struct Message_14075A140;
void sub_000000014075A140(Message_14075A140* pThis);   // 0x000000014075A140

struct Message_14074FF40;
void sub_000000014074FF40(Message_14074FF40* pThis);   // 0x000000014074FF40

struct Message_1407564D0;
void sub_00000001407564D0(Message_1407564D0* pThis);   // 0x00000001407564D0

struct Message_140754770;
void sub_0000000140754770(Message_140754770* pThis);   // 0x0000000140754770

struct Message_1407553C0;
void sub_00000001407553C0(Message_1407553C0* pThis);   // 0x00000001407553C0

struct Message_14074A380;
void sub_000000014074A380(Message_14074A380* pThis);   // 0x000000014074A380

struct Message_1407511C0;
void sub_00000001407511C0(Message_1407511C0* pThis);   // 0x00000001407511C0

struct Message_140752410;
void sub_0000000140752410(Message_140752410* pThis);   // 0x0000000140752410

struct Message_14074D640;
void sub_000000014074D640(Message_14074D640* pThis);   // 0x000000014074D640

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_140D762E0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140D762E0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pStr0;           // 0x18
    ProtoString_1413B9650* pStr1;           // 0x20
    Message_140748E70* pChild2;             // 0x28
    Message_14073D910* pChild3;             // 0x30
    Message_14073F9D0* pChild4;             // 0x38
    Message_14075A140* pChild5;             // 0x40
    List_1407245B0 tList48;                 // 0x48
    char pad58[0x8];                        // 0x58
    Message_14074FF40* pChild7;             // 0x60
    Message_1407564D0* pChild8;             // 0x68
    Message_140754770* pChild9;             // 0x70
    Message_1407553C0* pChild10;            // 0x78
    Message_14074A380* pChild11;            // 0x80
    Message_1407511C0* pChild12;            // 0x88
    Message_140752410* pChild13;            // 0x90
    Message_14074D640* pChild14;            // 0x98
    Message_140752410* pChild15;            // 0xA0

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140D762E0
void Message_140D762E0::Clear()
{
    if (aHasBits[0] & 0xBF)
    {
        // non-original: LTCG hoists g_0000000141DEAF58 across string clears
        auto* pEmpty = g_0000000141DEAF58;
        if (HasBit(0) && pStr0 != pEmpty)
            pStr0->Clear();
        if (HasBit(1) && pStr1 != pEmpty)
            pStr1->Clear();
        if (HasBit(2) && pChild2)
            sub_0000000140748E70(pChild2);
        if (HasBit(3) && pChild3)
            sub_000000014073D910(pChild3);
        if (HasBit(4) && pChild4)
            sub_000000014073F9D0(pChild4);
        if (HasBit(5) && pChild5)
            sub_000000014075A140(pChild5);
        if (HasBit(7) && pChild7)
            sub_000000014074FF40(pChild7);
    }
    if (aHasBits[0] & 0xFF00)
    {
        if (HasBit(8) && pChild8)
            sub_00000001407564D0(pChild8);
        if (HasBit(9) && pChild9)
            sub_0000000140754770(pChild9);
        if (HasBit(10) && pChild10)
            sub_00000001407553C0(pChild10);
        if (HasBit(11) && pChild11)
            sub_000000014074A380(pChild11);
        if (HasBit(12) && pChild12)
            sub_00000001407511C0(pChild12);
        if (HasBit(13) && pChild13)
            sub_0000000140752410(pChild13);
        if (HasBit(14) && pChild14)
            sub_000000014074D640(pChild14);
        if (HasBit(15) && pChild15)
            sub_0000000140752410(pChild15);
    }
    sub_00000001407245B0(&tList48);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
