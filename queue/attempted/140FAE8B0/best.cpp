// Destructor: destroys and frees the objects held in the 0x81 slots of the aligned inline table, detaches the
// handle at +0x9C0, drops the counted references at +0x9C0, +0x9B0 and +0x150, then runs the base destructor.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern void* g_00000001417B8A50[];   // 0x00000001417B8A50

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_0000000140FA2F70;
void sub_0000000140FA2F70(Object_0000000140FA2F70* pThis);   // 0x0000000140FA2F70
struct Handle_0000000140FAFA10;
void sub_0000000140FAFA10(Handle_0000000140FAFA10* pThis);   // 0x0000000140FAFA10

static inline void FreeMemory_140FAE8B0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

static inline void Release_140FAE8B0(Shared_0000000140614050* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        FreeMemory_140FAE8B0(pShared);
    }
}

struct Slot_140FAE8B0
{
    Shared_0000000140614050* pObject;
    int nValue;
};

struct Object_140FAE8B0
{
    void** volatile pVtbl;                              // 0x000
    char pad008[0x148];
    Shared_0000000140614050* pShared150;                // 0x150
    char pad158[0x858];
    Shared_0000000140614050* pShared9B0;                // 0x9B0
    char pad9B8[0x08];
    Shared_0000000140614050* pShared9C0;                // 0x9C0
};

// 0x0000000140FAE8B0
void sub_0000000140FAE8B0(Object_140FAE8B0* pThis)
{
    pThis->pVtbl = g_00000001417B8A50;
    Slot_140FAE8B0* pSlot = (Slot_140FAE8B0*)(((unsigned long long)pThis + 0x19B) & ~7ull);
    for (unsigned long long n = 0x81; n; --n, ++pSlot)
    {
        Shared_0000000140614050* pObject = pSlot->pObject;
        if (pObject)
        {
            pObject->Destroy(0);
            FreeMemory_140FAE8B0(pObject);
            pSlot->pObject = nullptr;
            pSlot->nValue = 0;
        }
    }
    sub_0000000140FAFA10((Handle_0000000140FAFA10*)&pThis->pShared9C0);
    Release_140FAE8B0(pThis->pShared9C0);
    Release_140FAE8B0(pThis->pShared9B0);
    Release_140FAE8B0(pThis->pShared150);
    sub_0000000140FA2F70((Object_0000000140FA2F70*)pThis);
}
