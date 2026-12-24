// Calls a callback for each item from the first item's start index up to one less than the smaller of the two limits,
// then destroys the callback (passed by value).
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Item_1406423A0
{
    char unk0x00[0x55C];
    int nFirst;                             // 0x55C
};

// The object a callback's tagged slot holds, inline or on the heap.
struct Held_1406423A0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(Item_1406423A0* const& pItem);
};

inline Held_1406423A0* GetHeld_1406423A0(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_1406423A0*)(pTagged->nValue & ~1ull) : (Held_1406423A0*)pTagged;
}

struct Callback_1406423A0
{
    Tagged14005F1C0 tTagged;                // 0x00

    Callback_1406423A0(const Callback_1406423A0& o);
    __forceinline ~Callback_1406423A0()
    {
        Held_1406423A0* pHeld = GetHeld_1406423A0(&tTagged);
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
    void operator()(Item_1406423A0* const& pItem) { GetHeld_1406423A0(&tTagged)->Invoke(pItem); }
};

struct Owner_1406423A0
{
    char unk0x00[0x1CC];
    int nLimitA;                            // 0x1CC
    Item_1406423A0** ppItems;               // 0x1D0
    int nLimitB;                            // 0x1D8

    void ForEach(Callback_1406423A0 fnCallback);
};

// 0x00000001406423A0
void Owner_1406423A0::ForEach(Callback_1406423A0 fnCallback)
{
    int nLimit = nLimitB < nLimitA ? nLimitB : nLimitA;
    long long nLast = nLimit - 1;
    for (long long i = ppItems[0]->nFirst; i <= nLast; ++i)
        fnCallback(ppItems[i]);
}
