// Destroys every engaged optional value in the array (0x50-byte entries, a polymorphic value at +8 with its engaged flag
// at +0x48), then frees the storage when it is owned (a negative capacity marks storage that is not).
struct Registry_14066C7B0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Value_14066C260
{
    virtual void Destroy(int nFlags);       // slot 0
};

struct Entry_14066C260
{
    char unk0x00[0x8];
    Value_14066C260 tValue;                 // 0x08
    char unk0x10[0x48 - 0x10];
    bool bEngaged;                          // 0x48
    char unk0x49[0x50 - 0x49];
};

struct Array_14066C260
{
    Entry_14066C260* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
};

// 0x000000014066C260
void sub_000000014066C260(Array_14066C260* pThis)
{
    Entry_14066C260* pEntry = pThis->pData;
    Entry_14066C260* pEnd = pEntry + pThis->nSize;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->bEngaged)
            pEntry->tValue.Destroy(0);
        pEntry->bEngaged = false;
    }
    if (pThis->nCapacity >= 0)
    {
        void* pData = pThis->pData;
        sub_000000014066C7B0()->Free(pData);
        pThis->pData = nullptr;
    }
}
