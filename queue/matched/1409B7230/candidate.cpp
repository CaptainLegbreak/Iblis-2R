struct Item_1409B7230
{
    char _pad00[0x10];
    void* pKey;                     // 0x10
};

struct Allocator_1409B7230
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_1409B7230
{
    char _pad000[0x10];
    Allocator_1409B7230* pAllocator;      // 0x10
    char _pad018[0x8D8 - 0x18];
    char tIndex[0x10];              // 0x8D8
};

void sub_00000001409A4740(char* pIndex, void* pKey);   // 0x00000001409A4740
// iblis: differs LTCG dropped the last two arguments at this call site (no r8/r9 setup in the original)

// 0x00000001409B7230
void sub_00000001409B7230(Owner_1409B7230* pOwner, Item_1409B7230* pItem)
{
    if (!pItem)
    {
        return;
    }
    sub_00000001409A4740(pOwner->tIndex, pItem->pKey);
    pOwner->pAllocator->Free(pItem);
}
