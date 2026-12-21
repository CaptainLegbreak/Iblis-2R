typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores

extern "C" long _InterlockedIncrement(long volatile* pAddend);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedExchangeAdd)

inline void FreeMemory_00000001408015D0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Item_00000001408015D0
{
    virtual void Destruct(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

struct Ref_00000001408015D0
{
    Item_00000001408015D0* p;

    explicit Ref_00000001408015D0(Item_00000001408015D0* pItem) : p(pItem)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~Ref_00000001408015D0()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destruct(0);
            FreeMemory_00000001408015D0(p);
        }
    }
};

void sub_0000000140801AC0(void* pArray);   // 0x0000000140801AC0

struct Holder_00000001408015D0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68(); virtual void Slot70(); virtual void Slot78();
    virtual void Slot80(); virtual void Slot88(); virtual void Slot90(); virtual void Slot98();
    virtual void SlotA0(); virtual void SlotA8(); virtual void SlotB0(); virtual void SlotB8();
    virtual void SlotC0(); virtual void SlotC8(); virtual void SlotD0();
    virtual void Remove(Item_00000001408015D0* pItem);          // 0xD8
    virtual void SlotE0(); virtual void SlotE8(); virtual void SlotF0(); virtual void SlotF8();
    virtual void Slot100(); virtual void Slot108(); virtual void Slot110();
    virtual void Detach(void** ppOut);                          // 0x118

    char tFirst[0x10];                      // 0x08
    Item_00000001408015D0** ppItems;        // 0x18
    unsigned int nItems;                    // 0x20
    char aUnk24[4];
    char tThird[0x10];                      // 0x28

    void Clear();
};

// Removes every item, last first (each kept alive by a reference across its Remove call), then destroys the three
// arrays.
// 0x00000001408015D0
void Holder_00000001408015D0::Clear()
{
    void* pDetached = nullptr;
    Detach(&pDetached);
    while (nItems)
    {
        Ref_00000001408015D0 tItem(ppItems[nItems - 1]);
        Remove(tItem.p);
    }
    sub_0000000140801AC0(tFirst);
    sub_0000000140801AC0(tThird);
    sub_0000000140801AC0(&ppItems);
}
