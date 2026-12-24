struct IAllocator141998D18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Entry_140160500
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    void* pOwned;                           // 0x10
    bool bFlag;                             // 0x18
};
struct Holder_140160500
{
    char aUnknown[0x558];
    Entry_140160500 tEntry;                 // 0x558
};

// Moves the entry into the holder: copies the two leading fields, takes over the owned block (freeing the one held before) and copies the flag.
// 0x0000000140160500
void sub_0000000140160500(Holder_140160500* pHolder, Entry_140160500* pSource)
{
    pHolder->tEntry.pFirst = pSource->pFirst;
    pHolder->tEntry.pSecond = pSource->pSecond;
    void* pOwned = pSource->pOwned;
    pSource->pOwned = 0;
    void* pOld = pHolder->tEntry.pOwned;
    pHolder->tEntry.pOwned = pOwned;
    if (pOld)
        ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pOld);
    pHolder->tEntry.bFlag = pSource->bFlag;
}
