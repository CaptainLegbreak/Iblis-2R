extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_0000000140847080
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
struct Link_140904D20
{
    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};
// The handle table: pages of slot indices and the slot array.
struct Table_140904D20
{
    void* p00;                                  // 0x00
    unsigned int** ppPages;                     // 0x08
    char pad10[0x28];
    Link_140904D20* pSlots;                     // 0x38
};
struct Pool_1405805A0;
struct Registry_1405805A0
{
    Pool_1405805A0& Assure();   // 0x00000001405805A0
};
struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
void sub_000000014087C3B0(Instance_1415BB0D0* pInstance, Link_140904D20* pLink);   // 0x000000014087C3B0

// Tells the shared instance that the object in the handle's slot goes, and releases it.
// 0x0000000140904D20
void sub_0000000140904D20(Registry_1405805A0* pRegistry, unsigned int nHandle)
{
    Table_140904D20* pTable = reinterpret_cast<Table_140904D20*>(&pRegistry->Assure());
    Link_140904D20* pSlot = &pTable->pSlots[pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
    Instance_1415BB0D0* pInstance = sub_000000014085BA30();
    sub_000000014087C3B0(pInstance, pSlot);
    RefCount_0000000140847080* pCount = pSlot->pRefCount;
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
