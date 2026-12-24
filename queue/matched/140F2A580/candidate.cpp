// Destructor: destroys and frees the objects held in the 0x81 slots of the aligned inline table, detaches the
// handle at +0x9C0, drops the counted references at +0x9C0, +0x9B0 and +0x150, then runs the base destructor.
#include <atomic>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern const char g_00000001416CB478[];   // 0x00000001416CB478

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs; // 0x08
};

struct Object_0000000140F1EC40;
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis); // 0x0000000140F1EC40
struct Handle_0000000140F2B6E0;
void sub_0000000140F2B6E0(Handle_0000000140F2B6E0* pThis); // 0x0000000140F2B6E0

static inline void FreeMemory_140F2A580(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

static inline void Release_140F2A580(Shared_00000001405A5060* pShared)
{
    if (pShared && ((*(std::atomic<int>*)(&pShared->nRefs))--) == 1)
    {
        pShared->Destroy(0);
        FreeMemory_140F2A580(pShared);
    }
}

struct Slot_140F2A580
{
    Shared_00000001405A5060* pObject;
    int nValue;
};

struct Object_140F2A580
{
    void** volatile pVtbl; // 0x000
    char pad008[0x148];
    Shared_00000001405A5060* pShared150; // 0x150
    char pad158[0x858];
    Shared_00000001405A5060* pShared9B0; // 0x9B0
    char pad9B8[0x08];
    Shared_00000001405A5060* pShared9C0; // 0x9C0
};

// 0x0000000140F2A580
void sub_0000000140F2A580(Object_140F2A580* pThis)
{
    pThis->pVtbl = ((void**)((char*)g_00000001416CB478));
    Slot_140F2A580* pSlot = (Slot_140F2A580*)(((unsigned long long)pThis + 0x19B) & ~7ull);
    for (unsigned long long n = 0x81; n; --n, ++pSlot)
    {
        Shared_00000001405A5060* pObject = pSlot->pObject;
        if (pObject)
        {
            pObject->Destroy(0);
            FreeMemory_140F2A580(pObject);
            pSlot->pObject = nullptr;
            pSlot->nValue = 0;
        }
    }
    sub_0000000140F2B6E0((Handle_0000000140F2B6E0*)&pThis->pShared9C0);
    Release_140F2A580(pThis->pShared9C0);
    Release_140F2A580(pThis->pShared9B0);
    Release_140F2A580(pThis->pShared150);
    sub_0000000140F1EC40((Object_0000000140F1EC40*)pThis);
}
