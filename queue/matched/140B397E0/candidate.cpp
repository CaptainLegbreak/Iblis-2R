#include <intrin.h>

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

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0

struct Handle_140B397E0
{
    Shared_140B38480* pObject;              // 0x00
};
void sub_0000000140B398A0(Shared_140B38480* pObject, Handle_140B397E0* pHandle, bool bFlag, int nValue, void* pFirst,
                          void* pSecond, int nThird);   // 0x0000000140B398A0

// Runs 0x140B398A0 on the handle's object while holding a reference to it, then clears the slot it looked up.
// 0x0000000140B397E0
void sub_0000000140B397E0(Handle_140B397E0* pHandle, bool bFlag, int nValue, void* pFirst, void* pSecond, int nThird)
{
    Shared_140B38480* pObject = pHandle->pObject;
    void** pSlot = ((void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)pObject->tTable));
    Ref_140B38480 tKeep(pObject);
    sub_0000000140B398A0(tKeep.p, pHandle, bFlag, nValue, pFirst, pSecond, nThird);
    if (pSlot)
        *pSlot = 0;
}
