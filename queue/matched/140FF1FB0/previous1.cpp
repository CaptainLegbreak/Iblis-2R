// Scalar deleting destructor: stops listening to the global manager's event at +0x138, drops the shared resource at
// +0x58 (destroying and freeing it on the last release), then frees the object when bit 0 is set.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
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
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores
inline void FreeMemory_140FF1FB0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_0000000140FF2490();   // 0x0000000140FF2490
struct Delegate_140FB5CD0
{
    void* pObject;                  // 0x00
    void (*pfnCallback)();          // 0x08
};
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0
struct Manager_140FF1FB0
{
    char aUnk000[0x138];
    char tListeners[0x8];                   // 0x138
};
extern Manager_140FF1FB0* g_0000000141DEA0B8;   // 0x0000000141DEA0B8
// iblis: differs read here only for its listener list at +0x138
struct Resource_140FF1FB0
{
    virtual ~Resource_140FF1FB0();
    volatile long nRefs;                    // 0x08
};
extern const char g_00000001417BA360[];   // 0x00000001417BA360
struct Object_140FF1FB0
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x50];
    Resource_140FF1FB0* pResource;          // 0x58
};
// 0x0000000140FF1FB0
Object_140FF1FB0* sub_0000000140FF1FB0(Object_140FF1FB0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417BA360;
    Delegate_140FB5CD0 tDelegate;
    tDelegate.pfnCallback = sub_0000000140FF2490;
    tDelegate.pObject = sub_00000001403264A0(pThis);
    sub_00000001409443A0(g_0000000141DEA0B8->tListeners, &tDelegate);
    Resource_140FF1FB0* pResource = pThis->pResource;
    if (pResource && _InterlockedExchangeAdd(&pResource->nRefs, -1) == 1)
    {
        pResource->~Resource_140FF1FB0();
        FreeMemory_140FF1FB0(pResource);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
