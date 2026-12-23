
#include <intrin.h>

struct Request_140B4C6C0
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
    Request_140B4C6C0* p;
    Ref_140B4C740(Request_140B4C6C0* pObject) : p(pObject) { if (p) p->AddRef(); }
    ~Ref_140B4C740() { if (p) p->Release(); }
};

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0
void sub_0000000140B4C580(Request_140B4C6C0* pThis);   // 0x0000000140B4C580

// Resets the object for a new pass with the flag and keeps it alive across the inner call, then clears the slot it looked up.
// 0x0000000140B4C740
void sub_0000000140B4C740(Request_140B4C6C0* pObject, bool bFlag)
{
    void** pSlot = ((void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)pObject->tTable));
    Ref_140B4C740 tKeep(pObject);
    pObject->pA8 = 0;
    pObject->b80 = false;
    pObject->b81 = bFlag;
    sub_0000000140B4C580(pObject);
    if (pSlot)
        *pSlot = 0;
}
