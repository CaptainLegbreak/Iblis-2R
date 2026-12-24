// Takes a free slot from the owner's mask under its lock: fails with E_INVALIDARG when the handle already holds one
// and E_OUTOFMEMORY when every slot is taken; otherwise keeps the slot number, marks it used and starts the handle.

#include <intrin.h>

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct Owner_00000001409ABF30
{
    unsigned char aLock[0x28];              // 0x00 (critical section)
    unsigned long long nUsed;               // 0x28
};

struct Lock_00000001409ABF30
{
    _RTL_CRITICAL_SECTION* pSection;

    Lock_00000001409ABF30(_RTL_CRITICAL_SECTION* p) : pSection(p)
    {
        if (pSection)
            EnterCriticalSection(pSection);
    }
    ~Lock_00000001409ABF30()
    {
        if (pSection)
            LeaveCriticalSection(pSection);
    }
};

struct Handle_00000001409ABF30
{
    unsigned int nSlot;                     // 0x00
    unsigned char a04[0x10];
    int n14;                                // 0x14
    bool bActive;                           // 0x18
    bool b19;                               // 0x19
    unsigned char a1A[6];
    Owner_00000001409ABF30* pOwner;         // 0x20
};

// 0x00000001409ABF30
long sub_00000001409ABF30(Handle_00000001409ABF30* pThis)
{
    Lock_00000001409ABF30 tLock((_RTL_CRITICAL_SECTION*)pThis->pOwner);
    if (pThis->bActive)
        return 0x80070057;
    Owner_00000001409ABF30* pOwner = pThis->pOwner;
    unsigned long nSlot;
    if (_BitScanForward64(&nSlot, ~pOwner->nUsed))
    {
        pThis->nSlot = nSlot;
        pOwner->nUsed |= 1ull << nSlot;
        pThis->n14 = 0;
        pThis->bActive = true;
        pThis->b19 = false;
        return 0;
    }
    return 0x8007000E;
}
