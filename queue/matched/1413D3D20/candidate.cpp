// Clears a generated (lite) message: its fields when set, its repeated fields, presence bits and unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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

struct List_1407245B0;
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Item_1413D3D20
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Clear();
};

struct RepeatedItems_1413D3D20
{
    Item_1413D3D20** ppItems;               // 0x00
    int nCount;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppItems[i]->Clear();
        nCount = 0;
    }
};

struct RepeatedStrings_1413D3D20
{
    void** ppItems;                         // 0x00
    int nCount;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10
};

struct Message_1413D3D20
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* pText38;         // 0x38
    ProtoString_1413B9650* pText40;         // 0x40
    RepeatedItems_1413D3D20 tItems48;       // 0x48
    ProtoString_1413B9650* pText60;         // 0x60
    RepeatedStrings_1413D3D20 tList68;      // 0x68
    int n80;                                // 0x80
    int n84;                                // 0x84
    ProtoString_1413B9650* pText88;         // 0x88
    int n90;                                // 0x90
    bool b94;                               // 0x94
    ProtoString_1413B9650* pText98;         // 0x98
    int nA0;                                // 0xA0

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001413D3D20
void Message_1413D3D20::Clear()
{
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    if (aHasBits[0] & 0xEB)
    {
        memset(&n80, 0, 8);
        if (HasBit(0) && pText38 != pEmpty)
            pText38->Clear();
        if (HasBit(1) && pText40 != pEmpty)
            pText40->Clear();
        if (HasBit(3) && pText60 != pEmpty)
            pText60->Clear();
        n90 = 0;
    }
    if (aHasBits[0] & 0xF00)
    {
        if (HasBit(8) && pText88 != pEmpty)
            pText88->Clear();
        if (HasBit(9) && pText98 != pEmpty)
            pText98->Clear();
        b94 = false;
        nA0 = 0;
    }
    tItems48.Clear();
    sub_00000001407245B0((List_1407245B0*)&tList68);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
