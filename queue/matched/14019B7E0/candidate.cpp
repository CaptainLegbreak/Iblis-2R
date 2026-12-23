struct IAllocator141A87F18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Entry_14019B7E0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    void* pOwned;                           // 0x10
    bool bFlag;                             // 0x18
};
struct Holder_14019B7E0
{
    char aUnknown[0x558];
    Entry_14019B7E0 tEntry;                 // 0x558
};

// Moves the entry into the holder: copies the two leading fields, takes over the owned block (freeing the one held before) and copies the flag.
// 0x000000014019B7E0
void sub_000000014019B7E0(Holder_14019B7E0* pHolder, Entry_14019B7E0* pSource)
{
    pHolder->tEntry.pFirst = pSource->pFirst;
    pHolder->tEntry.pSecond = pSource->pSecond;
    void* pOwned = pSource->pOwned;
    pSource->pOwned = 0;
    void* pOld = pHolder->tEntry.pOwned;
    pHolder->tEntry.pOwned = pOwned;
    if (pOld)
        ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Free(pOld);
    pHolder->tEntry.bFlag = pSource->bFlag;
}
