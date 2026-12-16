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

// One 0x110-byte slot: a shared object and its other data.
struct Slot_1401B17D0
{
    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
    char pad10[0x100];
};

// The handle table: pages of slot indices and the slot array.
struct Table_1401B17D0
{
    void* p00;                                  // 0x00
    unsigned int** ppPages;                     // 0x08
    char pad10[0x28];
    Slot_1401B17D0* pSlots;                     // 0x38
};

void* sub_00000001401B15C0(void* pSource);   // 0x00000001401B15C0
void sub_000000014064C150(Slot_1401B17D0* pSlot);   // 0x000000014064C150

// Releases the object held in the handle's slot.
// 0x00000001401B17D0
void sub_00000001401B17D0(void* pSource, unsigned int nHandle)
{
    Table_1401B17D0* pTable = static_cast<Table_1401B17D0*>(sub_00000001401B15C0(pSource));
    Slot_1401B17D0* pSlot = &pTable->pSlots[pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
    if (!pSlot->pObject)
        return;
    sub_000000014064C150(pSlot);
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
