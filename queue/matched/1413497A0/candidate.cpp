extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct List_1406B48B0;
void sub_00000001406B48B0(List_1406B48B0* pList);   // 0x00000001406B48B0

struct RepeatedInt_1413497A0
{
    int* pElements;                         // 0x00
    int nSize;                              // 0x08
    int nTotal;                             // 0x0C

    void Clear() { nSize = 0; }
};

struct Message_1413497A0
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long n38;                 // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    unsigned long long n48;                 // 0x48
    ProtoString_14132B2C0* pString50;       // 0x50
    unsigned long long n58;                 // 0x58
    char aList60[0x18];                     // 0x60 (cleared by 1406B48B0)
    int n78;                                // 0x78
    bool b7C;                               // 0x7C
    RepeatedInt_1413497A0 tInts;            // 0x80
    int n90;                                // 0x90

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// Clear() (lite): the set scalar and string fields, both repeated fields, the presence bits and the
// unknown-field bytes.
// 0x00000001413497A0
void Message_1413497A0::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        memset(&n48, 0, sizeof(n48));
        memset(&n58, 0, sizeof(n58));
        n38 = 0;
        if (HasBit(2) && pString40 != pEmpty)
            pString40->Clear();
        if (HasBit(5) && pString50 != pEmpty)
            pString50->Clear();
        n78 = 0;
    }
    if (aHasBits[0] & 0xC00)
    {
        b7C = false;
        n90 = 0;
    }
    sub_00000001406B48B0((List_1406B48B0*)aList60);
    tInts.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
