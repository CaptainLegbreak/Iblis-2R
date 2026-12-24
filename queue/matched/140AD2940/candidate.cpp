
#include <intrin.h>

struct Request_140AD2760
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

struct Ref_140AD2940
{
    Request_140AD2760* p;
    Ref_140AD2940(Request_140AD2760* pObject) : p(pObject) { if (p) p->AddRef(); }
    ~Ref_140AD2940() { if (p) p->Release(); }
};

struct ThreadLock_140AB2810;
ThreadLock_140AB2810* sub_0000000140AB2810(ThreadLock_140AB2810* pLock);   // 0x0000000140AB2810
bool sub_0000000140ABA020(void* pState, void* pResult);   // 0x0000000140ABA020
// iblis: differs the result is used here
void sub_0000000140AD2620(Request_140AD2760* pThis);   // 0x0000000140AD2620

// Resets the object for a new pass with the flag read from the request and keeps it alive across the inner call, then clears the slot it looked up.
// 0x0000000140AD2940
void sub_0000000140AD2940(Request_140AD2760* pObject, char* pRequest, void* pArg)
{
    bool bFlag = sub_0000000140ABA020(pRequest + 8, pArg);
    void** pSlot = ((void**)sub_0000000140AB2810((ThreadLock_140AB2810*)pObject->tTable));
    Ref_140AD2940 tKeep(pObject);
    pObject->pActive = 0;
    pObject->bPatchBusy = false;
    pObject->nPatchError = bFlag;
    sub_0000000140AD2620(pObject);
    if (pSlot)
        *pSlot = 0;
}
