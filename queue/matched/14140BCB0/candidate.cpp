// Clears a lite message: when any of its fields is set, zeroes the two scalars and clears the child message in place
// (its scalars, its two repeated message fields, its presence bits and unknown bytes); then clears its own presence
// bits and unknown bytes.

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10

    void Clear()
    {
        for (int i = 0; i < nCount; ++i)
            ppItems[i]->Reset();
        nCount = 0;
    }
};
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

// the unknown fields of a lite message: a string's data pointer and size
struct UnknownBytes_14140BCB0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

struct Child_14140BCB0
{
    const void* pVtbl;                      // 0x00
    UnknownBytes_14140BCB0 tUnknown;        // 0x08
    char _unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    char _unk0x34[4];
    unsigned long long n38;                 // 0x38
    List_1407245B0 tItems40;                // 0x40
    List_1407245B0 tItems58;                // 0x58
    unsigned long long n70;                 // 0x70

    void Clear()
    {
        if (nHasBits & 0x19)
        {
            memset(&n70, 0, sizeof(n70));
            n38 = 0;
        }
        tItems40.Clear();
        sub_00000001407245B0(&tItems58);
        memset(&nHasBits, 0, sizeof(nHasBits));
        tUnknown.Clear();
    }
};

struct Message_14140BCB0
{
    const void* pVtbl;                      // 0x00
    UnknownBytes_14140BCB0 tUnknown;        // 0x08
    char _unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    char _unk0x34[4];
    unsigned long long n38;                 // 0x38
    Child_14140BCB0* pChild;                // 0x40

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
    int n48;                                // 0x48
};

// 0x000000014140BCB0
void sub_000000014140BCB0(Message_14140BCB0* pThis)
{
    if (pThis->nHasBits & 7)
    {
        pThis->n38 = 0;
        if (pThis->HasBit(1))
        {
            if (pThis->pChild)
                pThis->pChild->Clear();
        }
        pThis->n48 = 0;
    }
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    pThis->tUnknown.Clear();
}
