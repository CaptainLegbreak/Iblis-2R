struct Item_141423720
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Repeated_141423720
{
    void* pArena;                   // 0x00
    Item_141423720** ppItems;       // 0x08
    int nSize;                      // 0x10
    int nCapacity;                  // 0x14
};

__forceinline bool AllInitialized_141423720(const Repeated_141423720& items)
{
    for (long long i = items.nSize - 1; i >= 0; --i)
    {
        if (!items.ppItems[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Message_141423720
{
    void* pVtbl;                    // 0x00
    void* pMetadata;                // 0x08
    char aUnknown10[0x20];          // 0x10
    unsigned int nHasBits;          // 0x30
    int nCachedSize;                // 0x34
    char aUnknown38[0x10];          // 0x38
    Repeated_141423720 first;       // 0x48
    Repeated_141423720 second;      // 0x60

    bool IsInitialized() const;
};

// 0x0000000141423720
bool Message_141423720::IsInitialized() const
{
    if ((nHasBits & 7) != 7)
        return false;
    if (!AllInitialized_141423720(first))
        return false;
    if (!AllInitialized_141423720(second))
        return false;
    return true;
}
