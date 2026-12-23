// Destroys every engaged optional value in the array (0x50-byte entries, a polymorphic value at +8 with its engaged flag
// at +0x48), then frees the storage when it is owned (a negative capacity marks storage that is not).
struct IAllocator_14053D7B0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Value_1406DBE90
{
    virtual void Destroy(int nFlags);       // slot 0
};

struct Entry_1406DBE90
{
    char unk0x00[0x8];
    Value_1406DBE90 tValue;                 // 0x08
    char unk0x10[0x48 - 0x10];
    bool bEngaged;                          // 0x48
    char unk0x49[0x50 - 0x49];
};

struct Array_1406DBE90
{
    Entry_1406DBE90* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

// 0x00000001406DBE90
void sub_00000001406DBE90(Array_1406DBE90* pThis)
{
    Entry_1406DBE90* pEntry = pThis->pData;
    Entry_1406DBE90* pEnd = pEntry + pThis->nSize;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->bEngaged)
            pEntry->tValue.Destroy(0);
        pEntry->bEngaged = false;
    }
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_00000001406DC3E0()->Free(pData);
        pThis->pData = nullptr;
    }
}
