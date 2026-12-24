extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

// One slot: a shared object.
struct Link_140893780
{
    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};
// The handle table: pages of slot indices and the slot array.
struct Table_140893780
{
    void* p00;                                  // 0x00
    unsigned int** ppPages;                     // 0x08
    char pad10[0x28];
    Link_140893780* pSlots;                     // 0x38
};
struct Pool_140511B90;
struct Registry_140511B90
{
    Pool_140511B90& Assure();   // 0x0000000140511B90
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_000000014080B1A0(Instance_14152C930* pInstance, Link_140893780* pLink);   // 0x000000014080B1A0

// Tells the shared instance that the object in the handle's slot goes, and releases it.
// 0x0000000140893780
void sub_0000000140893780(Registry_140511B90* pRegistry, unsigned int nHandle)
{
    Table_140893780* pTable = reinterpret_cast<Table_140893780*>(&pRegistry->Assure());
    Link_140893780* pSlot = &pTable->pSlots[pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
    Instance_14152C930* pInstance = sub_00000001407EA880();
    sub_000000014080B1A0(pInstance, pSlot);
    RefCount_00000001407D5F40* pCount = pSlot->pRefCount;
    pSlot->pObject = 0;
    pSlot->pRefCount = 0;
    if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
    {
        pCount->Destroy();
        long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
        if (nWeaks - 1 == 0)
            pCount->DeleteThis();
    }
}
