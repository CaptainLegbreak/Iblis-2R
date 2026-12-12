struct Item_140A29E40
{
    char _pad00[0x10];
    void* pKey;                     // 0x10
};

struct Allocator_140A29E40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Owner_140A29E40
{
    char _pad000[0x10];
    Allocator_140A29E40* pAllocator;      // 0x10
    char _pad018[0x8D8 - 0x18];
    char tIndex[0x10];              // 0x8D8
};

void sub_0000000140A17350(char* pIndex, void* pKey);   // 0x0000000140A17350
// iblis: differs LTCG dropped the last two arguments at this call site (no r8/r9 setup in the original)

// 0x0000000140A29E40
void sub_0000000140A29E40(Owner_140A29E40* pOwner, Item_140A29E40* pItem)
{
    if (!pItem)
    {
        return;
    }
    sub_0000000140A17350(pOwner->tIndex, pItem->pKey);
    pOwner->pAllocator->Free(pItem);
}
