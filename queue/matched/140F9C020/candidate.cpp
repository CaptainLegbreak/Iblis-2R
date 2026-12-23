// Ported by tools/clone_port.py from the verified 0x0000000140FA82B0 (sub_0000000140FA82B0): the same code once relocations are masked.
// Detaches a handle from its registry: if both the owner and the registry are set, looks up the registry's entry
// for the lazily numbered type id (under the registry lock) and tells it the owner is leaving, then drops the
// handle's reference to the owner (destroying and freeing it on the last one) and clears both fields.
#include <intrin.h>

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D37F34;   // 0x0000000141D37F34

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Owner_0000000140FA82B0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Registry_0000000140FA82B0;

struct Entry_0000000140FA82B0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void OnDetach(Registry_0000000140FA82B0* pRegistry, unsigned int nTypeId, Owner_0000000140FA82B0* pOwner);   // +0x30
};

struct Guard_0000000140FA82B0
{
    CRITICAL_SECTION* pLock;
    __forceinline explicit Guard_0000000140FA82B0(CRITICAL_SECTION* pIn) : pLock(pIn) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_0000000140FA82B0() { LeaveCriticalSection(pLock); }
};

struct Registry_0000000140FA82B0
{
    void* pVtbl;                                   // 0x00
    CRITICAL_SECTION tLock;                        // 0x08
    Entry_0000000140FA82B0** ppEntries;            // 0x30
    unsigned int nEntries;                         // 0x38

    __forceinline Entry_0000000140FA82B0* Find(unsigned int nTypeId)
    {
        Guard_0000000140FA82B0 tGuard(&tLock);
        if (nTypeId < nEntries)
            return ppEntries[nTypeId];
        return 0;
    }
};

struct Handle_0000000140FA82B0
{
    Owner_0000000140FA82B0* pOwner;                // 0x00
    Registry_0000000140FA82B0* pRegistry;          // 0x08
};

// 0x0000000140F9C020
void sub_0000000140F9C020(Handle_0000000140FA82B0* pThis)
{
    Owner_0000000140FA82B0* pOwner = pThis->pOwner;
    if (pOwner)
    {
        Registry_0000000140FA82B0* pRegistry = pThis->pRegistry;
        if (pRegistry)
        {
            unsigned int nTypeId = g_0000000141D37F34;
            if ((int)nTypeId < 0)
            {
                EnterCriticalSection(&g_0000000141EBB1C0);
                if (g_0000000141D37F34 < 0)
                    g_0000000141D37F34 = ++g_0000000141DEA0C8;
                LeaveCriticalSection(&g_0000000141EBB1C0);
                nTypeId = g_0000000141D37F34;
            }
            Entry_0000000140FA82B0* pEntry = pRegistry->Find(nTypeId);
            if (pEntry)
                pEntry->OnDetach(pRegistry, nTypeId, pOwner);
        }
    }
    Owner_0000000140FA82B0* pShared = pThis->pOwner;
    if (pShared)
    {
        pThis->pOwner = 0;
        if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
    pThis->pRegistry = 0;
}
