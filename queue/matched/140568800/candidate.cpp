// Returns the 0xD0-byte record for handle nHandle in the pool of one component type (the type id comes from
// sub_00000001401B4200). The pool is slot [type id] of the registry's 40-byte slot vector, or null when the type
// has no slot.
struct Record_140568800
{
    char aData[0xD0];
};
struct Pool_140568800
{
    void* pUnk00;
    unsigned int** ppPages;                 // 0x08
    char aUnk10[0x38 - 0x10];
    Record_140568800* pRecords;             // 0x38
};
struct Slot_140568800
{
    char aUnk00[0x20];
    Pool_140568800* pPool;                  // 0x20
};
struct SlotVector_140568800
{
    Slot_140568800* pBegin;                 // 0x00
    Slot_140568800* pEnd;                   // 0x08
};
struct Registry_140568800
{
    SlotVector_140568800* pSlots;           // 0x00
};

int sub_00000001401B4200();   // 0x00000001401B4200

inline Pool_140568800* GetPool_140568800(SlotVector_140568800* pSlots, unsigned int nType)
{
    if (nType < (unsigned long long)(pSlots->pEnd - pSlots->pBegin) && pSlots->pBegin[nType].pPool)
        return pSlots->pBegin[nType].pPool;
    return nullptr;
}

// 0x0000000140568800
Record_140568800* sub_0000000140568800(Registry_140568800* pRegistry, unsigned int nHandle)
{
    SlotVector_140568800* pSlots = pRegistry->pSlots;
    Pool_140568800* pPool = GetPool_140568800(pSlots, sub_00000001401B4200());
    return &pPool->pRecords[pPool->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
}
