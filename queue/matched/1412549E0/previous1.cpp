static __forceinline bool Check(bool b) { return b; }
struct Message_00000001412549E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Owner_00000001412549E0
{
    const void* pVtbl;                              // 0x00
    char unk0x08[0x10 - 0x08];
    unsigned int nHasBits;                          // 0x10
    char unk0x14[0x18 - 0x14];
    Message_00000001412549E0** ppItems;             // 0x18
    int nItems;                                     // 0x20
    char unk0x24[0x30 - 0x24];
    Message_00000001412549E0* pSub;                 // 0x30
};

extern Owner_00000001412549E0* g_0000000141E10140;   // 0x0000000141E10140
// iblis: differs the default instance, read here for its submessage at 0x30; the other unit only deletes it

// Message IsInitialized: every repeated item, then the optional submessage (or the default's) when its has-bit is set.
// 0x00000001412549E0
bool sub_00000001412549E0(Owner_00000001412549E0* pThis)
{
    for (long long i = pThis->nItems - 1; i >= 0; --i)
    {
        if (Check(!pThis->ppItems[i]->IsInitialized()))
            return false;
    }
    if (Check((pThis->nHasBits >> 1) & 1))
    {
        Message_00000001412549E0* pSub = pThis->pSub ? pThis->pSub : g_0000000141E10140->pSub;
        if (Check(!pSub->IsInitialized()))
            return false;
    }
    return true;
}
