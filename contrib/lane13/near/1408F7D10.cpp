struct IListener_140886920
{
    virtual void Slot0();
    virtual void OnClear(void** ppOwner);   // 0x08
};

extern unsigned long long g_0000000141C1DB28;   // 0x0000000141C1DB28, bit 0 set: pointer to the listener, else the listener itself

struct Item_140886920
{
    char data[0x60];
};

void sub_0000000140886F30(Item_140886920* pFirst, Item_140886920* pLast);   // 0x0000000140886F30

struct Owner_140886920
{
    char unk0x00[0x8];
    void* pOwner;                           // 0x08
    char unk0x10[0xC0];
    Item_140886920* pItems;                 // 0xD0
    unsigned long long nItems;              // 0xD8
};

inline bool IsIndirect(unsigned long long uValue)
{
    return (unsigned char)uValue & 1;
}

inline bool HasListener(unsigned long long uValue)
{
    return !IsIndirect(uValue) || (uValue & ~1ull);
}

inline IListener_140886920* GetListener(unsigned long long uValue)
{
    return IsIndirect(uValue) ? (IListener_140886920*)(uValue & ~1ull) : (IListener_140886920*)&g_0000000141C1DB28;
}

// Tells the global listener (when there is one) about the owner, then destroys every item and empties the list.
struct Tag_140886920
{
    unsigned long long nTag;

    bool IsHeap() const { return ((nTag & 1)); }
    bool IsSet() const { return !IsHeap() || ((unsigned int)nTag & ~1ull); }
    void* Get(void* pInline) const { auto t8_35 = (void*)(nTag & ~1ull);
return IsHeap() ? t8_35 : pInline; }
};
// 0x0000000140886920
void sub_0000000140886920(Owner_140886920* pThis)
{
    const Tag_140886920 tTag = { g_0000000141C1DB28 };
    if (tTag.IsSet())
    {
        void* pOwner = pThis->pOwner;
        ((IListener_140886920*)tTag.Get(&g_0000000141C1DB28))->OnClear(&pOwner);
    }
    sub_0000000140886F30(pThis->pItems, pThis->pItems + pThis->nItems);
    pThis->nItems = 0;
}
