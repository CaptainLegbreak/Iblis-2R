// Scalar deleting destructor: takes this object's handler off the global event, frees the table at 0x30,
// deletes the lock, leaves the base vtable and frees the object when bit 0 of nFlags is set.
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)
extern int g_0000000141D38140;   // 0x0000000141D38140
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_00000001407E7E40(void* pDst, const void* pSrc, unsigned long long nBytes);   // 0x00000001407E7E40
struct sub_0000000140F14C40_Guard;
void sub_000000014093E9A0(sub_0000000140F14C40_Guard* pGuard, void* pMutex);   // 0x000000014093E9A0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// Holds a spin lock while it lives.
struct SpinGuard_140FA8870
{
    long volatile* pLock;
    __forceinline explicit SpinGuard_140FA8870(long volatile* p) { sub_000000014093E9A0(reinterpret_cast<sub_0000000140F14C40_Guard*>(this), (void*)p); }
    __forceinline ~SpinGuard_140FA8870()
    {
        _mm_mfence();
        _InterlockedExchange(pLock, 0);
    }
};
// A bound call: an object and the function to call with it.
struct Delegate_140FA8870
{
    void* pObject;                          // 0x00
    void (*pfnCall)(void*);                 // 0x08
};
struct Event_140FA8870
{
    Delegate_140FA8870* pData;              // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    long volatile nLock;                    // 0x10
    volatile int nVersion;                  // 0x14 (non-original: volatile keeps the load, add and store apart)
    __forceinline unsigned int FindLast(const Delegate_140FA8870* pItems, void* pObject, void (*pfnCall)(void*)) const
    {
        for (unsigned int i = nSize; i;)
        {
            --i;
            if (pItems[i].pObject == pObject && pItems[i].pfnCall == pfnCall)
                return i;
        }
        return g_0000000141D38140;
    }
    __forceinline void Remove(void* pObject, void (*pfnCall)(void*))
    {
        unsigned int nCount = nSize;
        Delegate_140FA8870* pItems = pData;
        unsigned int nIndex = FindLast(pItems, pObject, pfnCall);
        if (nIndex == (unsigned int)g_0000000141D38140)
            return;
        unsigned int nAfter = nCount - (nIndex + 1);
        if (nAfter)
            sub_00000001407E7E40(&pItems[nIndex], &pItems[nIndex + 1], (unsigned long long)nAfter * sizeof(Delegate_140FA8870));
        nSize = nIndex + nAfter;
        ++nVersion;
    }
};
extern char g_0000000141EBB618;   // 0x0000000141EBB618
void sub_0000000140FA9DC0(void* pObject);   // 0x0000000140FA9DC0

struct Table_1407FD730
{
    void* p00;                              // 0x00
    void* pData;                            // 0x08
};
void sub_00000001407FD730(Table_1407FD730* pTable);   // 0x00000001407FD730
extern const char g_00000001417B7CB8[];   // 0x00000001417B7CB8
extern const char g_00000001417AFE28[];   // 0x00000001417AFE28
struct Object_140FA8870
{
    const void* pVtbl;                      // 0x00
    char tLock[0x28];                       // 0x08
    Table_1407FD730 tTable;                 // 0x30
};
// 0x0000000140FA8870
Object_140FA8870* sub_0000000140FA8870(Object_140FA8870* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417B7CB8;
    Event_140FA8870* pEvent = reinterpret_cast<Event_140FA8870*>(&g_0000000141EBB618);
    {
        SpinGuard_140FA8870 tGuard(&pEvent->nLock);
        pEvent->Remove(pThis, sub_0000000140FA9DC0);
    }
    sub_00000001407FD730(&pThis->tTable);
    if (pThis->tTable.pData)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->tTable.pData, 0);
        else
            sub_00000001407E3030(pThis->tTable.pData, 0);
        pThis->tTable.pData = nullptr;
    }
    DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pThis->tLock));
    pThis->pVtbl = g_00000001417AFE28;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
