// Frees the shared block through the owner's allocator, flags the owner unless asked to keep it quiet, and notifies
// the listener member.
struct IAllocator_141383C60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Shared_141383C60
{
    char unk0x000[0x28];
    IAllocator_141383C60* pAllocator;   // 0x28
    char unk0x030[0x2C0];
    void* pBlock;   // 0x2F0
    bool bReleased;   // 0x2F8
};
struct Owner_141383C60
{
    void* p00;   // 0x00
    Shared_141383C60* pShared;   // 0x08
    char listener[1];   // 0x10
};
void sub_000000014137BAD0(void* pListener);   // 0x000000014137BAD0

// 0x0000000141383C60
void sub_0000000141383C60(Owner_141383C60* pThis, const bool* pQuiet)
{
    bool bQuiet = *pQuiet;
    Shared_141383C60* pShared = pThis->pShared;
    if (pShared->pBlock)
    {
        pShared->pAllocator->Free(pShared->pBlock);
        pThis->pShared->pBlock = 0;
        if (!bQuiet)
            pThis->pShared->bReleased = true;
        sub_000000014137BAD0(pThis->listener);
    }
}
