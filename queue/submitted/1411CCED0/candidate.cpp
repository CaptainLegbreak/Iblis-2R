struct Item_1411CCED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Repeated_1411CCED0
{
    Item_1411CCED0** ppItems;       // 0x00
    int nSize;                      // 0x08
    int nCapacity;                  // 0x0C
};

inline bool AllInitialized_1411CCED0(const Repeated_1411CCED0& items)
{
    for (long long i = items.nSize - 1; i >= 0; --i)
    {
        if (!items.ppItems[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Message_1411CCED0
{
    void* pVtbl;                    // 0x00
    void* pMetadata;                // 0x08
    unsigned int nHasBits;          // 0x10
    int nCachedSize;                // 0x14
    Item_1411CCED0* pSub;           // 0x18
    Repeated_1411CCED0 items;       // 0x20

    bool IsInitialized() const;
};

extern Message_1411CCED0* g_0000000141E0FBA0;   // 0x0000000141E0FBA0

// 0x00000001411CCED0
bool Message_1411CCED0::IsInitialized() const
{
    if ((nHasBits & 1) != 1)
        return false;
    if (static_cast<bool>((nHasBits >> 1) & 1))
    {
        Item_1411CCED0* pMessage = pSub ? pSub : g_0000000141E0FBA0->pSub;
        if (!pMessage->IsInitialized())
            return false;
    }
    if (!AllInitialized_1411CCED0(items))
        return false;
    return true;
}
