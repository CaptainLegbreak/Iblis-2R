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

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_141407B40
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char pad18[0x18];
    unsigned int nHasBits;                  // 0x30
    char pad34[4];
    unsigned long long n38;                 // 0x38
    ProtoString_1413B9650* pString1;        // 0x40
    unsigned long long n48;                 // 0x48
    List_1407245B0 tList;                   // 0x50
    ProtoString_1413B9650* pString5;        // 0x68
    unsigned long long n70;                 // 0x70
    ProtoString_1413B9650* pString9;        // 0x78
    int n80;                                // 0x80
};

// Lite Clear: resets the set scalar fields and strings, the repeated field, the has-bits and the unknown fields.
// 0x0000000141407B40
void sub_0000000141407B40(Message_141407B40* pThis)
{
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    if (pThis->nHasBits & 0xF7)
    {
        memset(&pThis->n70, 0, sizeof(pThis->n70));
        pThis->n38 = 0;
        if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        {
            if (pThis->pString1 != pEmpty)
                pThis->pString1->Clear();
        }
        pThis->n48 = 0;
        if ((unsigned char)(pThis->nHasBits >> 5) & 1)
        {
            if (pThis->pString5 != pEmpty)
                pThis->pString5->Clear();
        }
    }
    if (pThis->nHasBits & 0x300)
    {
        pThis->n80 = 0;
        if ((unsigned char)(pThis->nHasBits >> 9) & 1)
        {
            if (pThis->pString9 != pEmpty)
                pThis->pString9->Clear();
        }
    }
    sub_00000001407245B0(&pThis->tList);
    memset(&pThis->nHasBits, 0, 4);
    pThis->tUnknown.Clear();
}
