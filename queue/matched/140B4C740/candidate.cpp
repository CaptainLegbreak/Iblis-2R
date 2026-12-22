
#include <intrin.h>

struct Shared_140B4C740
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefs;                // 0x08
    char unk0x0C[0x38 - 0x0C];
    char tTable[0x48];                  // 0x38
    bool b80;                           // 0x80
    bool b81;                           // 0x81
    char unk0x82[0xA8 - 0x82];
    void* pA8;                          // 0xA8

    void AddRef() { _InterlockedExchangeAdd(&nRefs, 1); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy();
    }
};

struct Ref_140B4C740
{
    Shared_140B4C740* p;
    Ref_140B4C740(Shared_140B4C740* pObject) : p(pObject) { if (p) p->AddRef(); }
    ~Ref_140B4C740() { if (p) p->Release(); }
};

void** sub_0000000140B2C8B0(void* pTable);   // 0x0000000140B2C8B0
void sub_0000000140B4C580(Shared_140B4C740* pObject);   // 0x0000000140B4C580

// Resets the object for a new pass with the flag and keeps it alive across the inner call, then clears the slot it looked up.
// 0x0000000140B4C740
void sub_0000000140B4C740(Shared_140B4C740* pObject, bool bFlag)
{
    void** pSlot = sub_0000000140B2C8B0(pObject->tTable);
    Ref_140B4C740 tKeep(pObject);
    pObject->pA8 = 0;
    pObject->b80 = false;
    pObject->b81 = bFlag;
    sub_0000000140B4C580(pObject);
    if (pSlot)
        *pSlot = 0;
}
