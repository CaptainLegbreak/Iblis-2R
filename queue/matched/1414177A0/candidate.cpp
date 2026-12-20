struct Item_1414177A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Repeated_1414177A0
{
    void* pArena;                   // 0x00
    Item_1414177A0** ppItems;       // 0x08
    int nSize;                      // 0x10
    int nCapacity;                  // 0x14
};

__forceinline bool AllInitialized_1414177A0(const Repeated_1414177A0& items)
{
    for (long long i = items.nSize - 1; i >= 0; --i)
    {
        if (!items.ppItems[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Message_1414177A0
{
    void* pVtbl;                    // 0x00
    void* pMetadata;                // 0x08
    char aUnknown10[0x20];          // 0x10
    unsigned int nHasBits;          // 0x30
    int nCachedSize;                // 0x34
    Repeated_1414177A0 first;       // 0x38
    Repeated_1414177A0 second;      // 0x50

    bool IsInitialized() const;
};

// 0x00000001414177A0
bool Message_1414177A0::IsInitialized() const
{
    if ((nHasBits & 1) != 1)
        return false;
    if (!AllInitialized_1414177A0(first))
        return false;
    if (!AllInitialized_1414177A0(second))
        return false;
    return true;
}
