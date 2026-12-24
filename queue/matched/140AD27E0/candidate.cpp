
#include <intrin.h>

struct Request_140AD2760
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

struct Ref_140AD27E0
{
    Request_140AD2760* p;
    Ref_140AD27E0(Request_140AD2760* pObject) : p(pObject) { if (p) p->AddRef(); }
    ~Ref_140AD27E0() { if (p) p->Release(); }
};

struct ThreadLock_140AB2810;
ThreadLock_140AB2810* sub_0000000140AB2810(ThreadLock_140AB2810* pLock);   // 0x0000000140AB2810
void sub_0000000140AD2620(Request_140AD2760* pThis);   // 0x0000000140AD2620

// Resets the object for a new pass with the flag and keeps it alive across the inner call, then clears the slot it looked up.
// 0x0000000140AD27E0
void sub_0000000140AD27E0(Request_140AD2760* pObject, bool bFlag)
{
    void** pSlot = ((void**)sub_0000000140AB2810((ThreadLock_140AB2810*)pObject->tTable));
    Ref_140AD27E0 tKeep(pObject);
    pObject->pA8 = 0;
    pObject->b80 = false;
    pObject->b81 = bFlag;
    sub_0000000140AD2620(pObject);
    if (pSlot)
        *pSlot = 0;
}
