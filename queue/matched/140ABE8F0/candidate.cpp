// Ported by tools/clone_port.py from the verified 0x0000000140ABE4C0 (sub_0000000140ABE4C0): the same code once relocations are masked.

#include <intrin.h>

struct Shared_140ABE4C0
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

struct Ref_140ABE4C0
{
    Shared_140ABE4C0* p;
    Ref_140ABE4C0(Shared_140ABE4C0* pObject) : p(pObject) { if (p) p->AddRef(); }
    ~Ref_140ABE4C0() { if (p) p->Release(); }
};

struct ThreadLock_140AB2810;
ThreadLock_140AB2810* sub_0000000140AB2810(ThreadLock_140AB2810* pLock);   // 0x0000000140AB2810
void sub_0000000140ABE970(Shared_140ABE4C0* pObject, bool bFlag);   // 0x0000000140ABE970

// Keeps the object alive across the inner call, then clears the slot it looked up.
// 0x0000000140ABE8F0
void sub_0000000140ABE8F0(Shared_140ABE4C0* pObject, bool bFlag)
{
    void** pSlot = ((void**)sub_0000000140AB2810((ThreadLock_140AB2810*)pObject->tTable));
    Ref_140ABE4C0 tKeep(pObject);
    sub_0000000140ABE970(tKeep.p, bFlag);
    if (pSlot)
        *pSlot = 0;
}
