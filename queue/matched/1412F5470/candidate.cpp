// Frees the shared block through the owner's allocator, flags the owner unless asked to keep it quiet, and notifies
// the listener member.
struct IAllocator_1412F5470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Shared_1412F5470
{
    char unk0x000[0x28];
    IAllocator_1412F5470* pAllocator;   // 0x28
    char unk0x030[0x2C8];
    void* pBlock;   // 0x2F0
    bool bReleased;   // 0x2F8
};
struct Owner_1412F5470
{
    void* p00;   // 0x00
    Shared_1412F5470* pShared;   // 0x08
    char listener[1];   // 0x10
};
void sub_00000001412ED280(void* pListener);   // 0x00000001412ED280

// 0x00000001412F5470
void sub_00000001412F5470(Owner_1412F5470* pThis, const bool* pQuiet)
{
    bool bQuiet = *pQuiet;
    Shared_1412F5470* pShared = pThis->pShared;
    if (pShared->pBlock)
    {
        pShared->pAllocator->Free(pShared->pBlock);
        pThis->pShared->pBlock = 0;
        if (!bQuiet)
            pThis->pShared->bReleased = true;
        sub_00000001412ED280(pThis->listener);
    }
}
