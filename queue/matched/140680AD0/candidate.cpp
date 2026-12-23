struct IAllocator141A87F18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Entry_140680AD0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    void* pOwned;                           // 0x10
    bool bFlag;                             // 0x18
};
struct Holder_140680AD0
{
    char aUnknown[0xE0];
    Entry_140680AD0 tEntry;                 // 0xE0
};

// Moves the entry into the holder: copies the two leading fields, takes over the owned block (freeing the one held before) and copies the flag.
// 0x0000000140680AD0
void sub_0000000140680AD0(Holder_140680AD0* pHolder, Entry_140680AD0* pSource)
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
