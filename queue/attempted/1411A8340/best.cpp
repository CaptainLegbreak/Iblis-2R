struct Item_1411A8340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Repeated_1411A8340
{
    void* pArena;                   // 0x00
    Item_1411A8340** ppItems;       // 0x08
    int nSize;                      // 0x10
    int nCapacity;                  // 0x14
};

inline bool AllInitialized_1411A8340(const Repeated_1411A8340& items)
{
    for (long long i = items.nSize - 1; i >= 0; --i)
    {
        if (!items.ppItems[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Message_1411A8340
{
    void* pVtbl;                    // 0x00
    void* pMetadata;                // 0x08
    Repeated_1411A8340 first;       // 0x10
    Repeated_1411A8340 second;      // 0x28

    bool IsInitialized() const;
};

// 0x00000001411A8340
bool Message_1411A8340::IsInitialized() const
{
    if (!AllInitialized_1411A8340(first))
        return false;
    if (!AllInitialized_1411A8340(second))
        return false;
    return true;
}
