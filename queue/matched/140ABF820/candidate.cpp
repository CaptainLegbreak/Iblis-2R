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

struct Handle_140ABF820
{
    Shared_140ABE4C0* pObject;              // 0x00
};
void sub_0000000140ABF8E0(Shared_140ABE4C0* pObject, Handle_140ABF820* pHandle, bool bFlag, int nValue, void* pFirst,
                          void* pSecond, int nThird);   // 0x0000000140ABF8E0

// Runs 0x140ABF8E0 on the handle's object while holding a reference to it, then clears the slot it looked up.
// 0x0000000140ABF820
void sub_0000000140ABF820(Handle_140ABF820* pHandle, bool bFlag, int nValue, void* pFirst, void* pSecond, int nThird)
{
    Shared_140ABE4C0* pObject = pHandle->pObject;
    void** pSlot = ((void**)sub_0000000140AB2810((ThreadLock_140AB2810*)pObject->tTable));
    Ref_140ABE4C0 tKeep(pObject);
    sub_0000000140ABF8E0(tKeep.p, pHandle, bFlag, nValue, pFirst, pSecond, nThird);
    if (pSlot)
        *pSlot = 0;
}
