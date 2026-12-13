struct IListener_1408F7D10
{
    virtual void Slot0();
    virtual void OnClear(void** ppOwner);   // 0x08
};

extern unsigned long long g_0000000141D0CCF8;   // 0x0000000141D0CCF8, bit 0 set: pointer to the listener, else the listener itself

struct Item_1408F7D10
{
    char data[0x60];
};

void sub_00000001408F8320(Item_1408F7D10* pFirst, Item_1408F7D10* pLast);   // 0x00000001408F8320

struct Owner_1408F7D10
{
    char unk0x00[0x8];
    void* pOwner;                           // 0x08
    char unk0x10[0xC0];
    Item_1408F7D10* pItems;                 // 0xD0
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

inline IListener_1408F7D10* GetListener(unsigned long long uValue)
{
    return IsIndirect(uValue) ? (IListener_1408F7D10*)(uValue & ~1ull) : (IListener_1408F7D10*)&g_0000000141D0CCF8;
}

// Tells the global listener (when there is one) about the owner, then destroys every item and empties the list.
// 0x00000001408F7D10
void sub_00000001408F7D10(Owner_1408F7D10* pThis)
{
    unsigned long long uValue = g_0000000141D0CCF8;
    if (HasListener(uValue))
    {
        void* pOwner = pThis->pOwner;
        GetListener(uValue)->OnClear(&pOwner);
    }
    sub_00000001408F8320(pThis->pItems, pThis->pItems + pThis->nItems);
    pThis->nItems = 0;
}
