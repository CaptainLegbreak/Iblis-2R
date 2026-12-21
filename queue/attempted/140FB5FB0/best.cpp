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
extern int g_0000000141D37F30;   // 0x0000000141D37F30

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Registry_140FB5FB0;

struct Handler_140FB5FB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnDetach(Registry_140FB5FB0* pRegistry, unsigned int nTypeId, Shared_0000000140614050* pObject);
};

struct Registry_140FB5FB0
{
    void* pVtbl;                            // 0x00
    CRITICAL_SECTION tLock;                 // 0x08
    Handler_140FB5FB0** ppHandlers;         // 0x30
    unsigned int nHandlers;                 // 0x38
};

struct Handle_140FB5FB0
{
    SharedRef_0000000140614050 tObject;     // 0x00
    Registry_140FB5FB0* pRegistry;          // 0x08
};

inline int GetTypeId_140FB5FB0()
{
    int nTypeId = g_0000000141D37F30;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D37F30 < 0)
            g_0000000141D37F30 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
        nTypeId = g_0000000141D37F30;
    }
    return nTypeId;
}

// Detaches the handle: tells the registry's handler for this type, drops the object and forgets the registry.
// 0x0000000140FB5FB0
void sub_0000000140FB5FB0(Handle_140FB5FB0* pThis)
{
    Shared_0000000140614050* pObject = pThis->tObject.pShared;
    if (!pObject)
        return;
    Registry_140FB5FB0* pRegistry = pThis->pRegistry;
    if (pRegistry)
    {
        unsigned int nTypeId = GetTypeId_140FB5FB0();
        EnterCriticalSection(&pRegistry->tLock);
        if (nTypeId < pRegistry->nHandlers)
        {
            Handler_140FB5FB0* pHandler = pRegistry->ppHandlers[nTypeId];
            LeaveCriticalSection(&pRegistry->tLock);
            if (pHandler)
                pHandler->OnDetach(pRegistry, nTypeId, pObject);
        }
        else
        {
            LeaveCriticalSection(&pRegistry->tLock);
        }
    }
    sub_000000014061D0E0(&pThis->tObject, 0);
    pThis->pRegistry = 0;
}
