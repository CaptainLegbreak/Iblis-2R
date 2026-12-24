// Returns the 0xD0-byte record for handle nHandle in the pool of one component type (the type id comes from
// sub_00000001401768B0). The pool is slot [type id] of the registry's 40-byte slot vector, or null when the type
// has no slot.
struct Record_1404F9DF0
{
    char aData[0xD0];
};
struct Pool_1404F9DF0
{
    void* pUnk00;
    unsigned int** ppPages;                 // 0x08
    char aUnk10[0x38 - 0x10];
    Record_1404F9DF0* pRecords;             // 0x38
};
struct Slot_1404F9DF0
{
    char aUnk00[0x20];
    Pool_1404F9DF0* pPool;                  // 0x20
};
struct SlotVector_1404F9DF0
{
    Slot_1404F9DF0* pBegin;                 // 0x00
    Slot_1404F9DF0* pEnd;                   // 0x08
};
struct Registry_1404F9DF0
{
    SlotVector_1404F9DF0* pSlots;           // 0x00
};

int sub_00000001401768B0();   // 0x00000001401768B0

inline Pool_1404F9DF0* GetPool_1404F9DF0(SlotVector_1404F9DF0* pSlots, unsigned int nType)
{
    if (nType < (unsigned long long)(pSlots->pEnd - pSlots->pBegin) && pSlots->pBegin[nType].pPool)
        return pSlots->pBegin[nType].pPool;
    return nullptr;
}

// 0x00000001404F9DF0
Record_1404F9DF0* sub_00000001404F9DF0(Registry_1404F9DF0* pRegistry, unsigned int nHandle)
{
    SlotVector_1404F9DF0* pSlots = pRegistry->pSlots;
    Pool_1404F9DF0* pPool = GetPool_1404F9DF0(pSlots, sub_00000001401768B0());
    return &pPool->pRecords[pPool->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
}
