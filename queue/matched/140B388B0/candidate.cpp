// Ported by tools/clone_port.py from the verified 0x0000000140B38480 (sub_0000000140B38480): the same code once relocations are masked.
extern "C" long _InterlockedExchangeAdd(long volatile* pnValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_140B38480
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefs;                // 0x08
    char unk0x0C[0x38 - 0x0C];
    char tTable[0x8];                   // 0x38

    void AddRef() { _InterlockedExchangeAdd(&nRefs, 1); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy();
    }
};

struct Ref_140B38480
{
    Shared_140B38480* p;
    Ref_140B38480(Shared_140B38480* pObject) : p(pObject) { if (p) p->AddRef(); }
    ~Ref_140B38480() { if (p) p->Release(); }
};

void** sub_0000000140B2C8B0(void* pTable);   // 0x0000000140B2C8B0
void sub_0000000140B38930(Shared_140B38480* pObject, bool bFlag);   // 0x0000000140B38930

// Keeps the object alive across the inner call, then clears the slot it looked up.
// 0x0000000140B388B0
void sub_0000000140B388B0(Shared_140B38480* pObject, bool bFlag)
{
    void** pSlot = sub_0000000140B2C8B0(pObject->tTable);
    Ref_140B38480 tKeep(pObject);
    sub_0000000140B38930(tKeep.p, bFlag);
    if (pSlot)
        *pSlot = 0;
}
