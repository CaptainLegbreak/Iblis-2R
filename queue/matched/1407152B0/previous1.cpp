// Clears the message: its thirteen child messages (first inlined), presence bits and unknown fields.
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

struct UnknownField_1407152B0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1407152B0
{
    UnknownField_1407152B0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1407152B0
{
    UnknownFields_1407152B0* pFields;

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

struct Message_14074C810;
void sub_000000014074C810(Message_14074C810* pThis);   // 0x000000014074C810

struct Message_14074D640;
void sub_000000014074D640(Message_14074D640* pThis);   // 0x000000014074D640

struct Message_140753420;
void sub_0000000140753420(Message_140753420* pThis);   // 0x0000000140753420

struct Child0_1407152B0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1407152B0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long aValues18[2];        // 0x18
    ProtoString_1413B9650* pName;           // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 7)
        {
            memset(aValues18, 0, sizeof(aValues18));
            if (HasBit(2) && pName != g_0000000141DEAF58)
                pName->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1407152B0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1407152B0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child0_1407152B0* pChild0;              // 0x18
    Message_140748E70* pChild1;             // 0x20
    Message_14074FF40* pChild2;             // 0x28
    Message_1407564D0* pChild3;             // 0x30
    Message_140754770* pChild4;             // 0x38
    Message_1407553C0* pChild5;             // 0x40
    Message_14074A380* pChild6;             // 0x48
    Message_1407511C0* pChild7;             // 0x50
    Message_140752410* pChild8;             // 0x58
    Message_14074C810* pChild9;             // 0x60
    Message_14074D640* pChild10;            // 0x68
    Message_140753420* pChild11;            // 0x70
    Message_140752410* pChild12;            // 0x78

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001407152B0
void Message_1407152B0::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        if (HasBit(0) && pChild0)
            pChild0->Clear();
        if (HasBit(1) && pChild1)
            sub_0000000140748E70(pChild1);
        if (HasBit(2) && pChild2)
            sub_000000014074FF40(pChild2);
        if (HasBit(3) && pChild3)
            sub_00000001407564D0(pChild3);
        if (HasBit(4) && pChild4)
            sub_0000000140754770(pChild4);
        if (HasBit(5) && pChild5)
            sub_00000001407553C0(pChild5);
        if (HasBit(6) && pChild6)
            sub_000000014074A380(pChild6);
        if (HasBit(7) && pChild7)
            sub_00000001407511C0(pChild7);
    }
    if (aHasBits[0] & 0x1F00)
    {
        if (HasBit(8) && pChild8)
            sub_0000000140752410(pChild8);
        if (HasBit(9) && pChild9)
            sub_000000014074C810(pChild9);
        if (HasBit(10) && pChild10)
            sub_000000014074D640(pChild10);
        if (HasBit(11) && pChild11)
            sub_0000000140753420(pChild11);
        if (HasBit(12) && pChild12)
            sub_0000000140752410(pChild12);
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
