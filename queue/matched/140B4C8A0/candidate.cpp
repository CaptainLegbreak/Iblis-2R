
#include <intrin.h>

struct Request_140B4C6C0
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefs;                // 0x08
    char unk0x0C[0x38 - 0x0C];
    char tTable[0x58];                  // 0x38
    bool bPatchBusy;                           // 0x90
    bool nPatchError;                           // 0x91
    char unk0x92[0xB0 - 0x92];
    void* pActive;                          // 0xB0

    void AddRef() { _InterlockedExchangeAdd(&nRefs, 1); }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            Destroy();
    }
};

struct Ref_140B4C8A0
{
    Request_140B4C6C0* p;
    Ref_140B4C8A0(Request_140B4C6C0* pObject) : p(pObject) { if (p) p->AddRef(); }
    ~Ref_140B4C8A0() { if (p) p->Release(); }
};

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0
bool sub_0000000140B33FE0(void* pState, void* pResult);   // 0x0000000140B33FE0
// iblis: differs the result is used here
void sub_0000000140B4C580(Request_140B4C6C0* pThis);   // 0x0000000140B4C580

// Resets the object for a new pass with the flag read from the request and keeps it alive across the inner call, then clears the slot it looked up.
// 0x0000000140B4C8A0
void sub_0000000140B4C8A0(Request_140B4C6C0* pObject, char* pRequest, void* pArg)
{
    bool bFlag = sub_0000000140B33FE0(pRequest + 8, pArg);
    void** pSlot = ((void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)pObject->tTable));
    Ref_140B4C8A0 tKeep(pObject);
    pObject->pActive = 0;
    pObject->bPatchBusy = false;
    pObject->nPatchError = bFlag;
    sub_0000000140B4C580(pObject);
    if (pSlot)
        *pSlot = 0;
}
