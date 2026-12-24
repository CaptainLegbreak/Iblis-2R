// Source by chat 2r-cl07 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140F52A20(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

extern const char g_00000001416CC788[];   // 0x00000001416CC788

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;

    ~SharedRef_00000001405A5060();   // 0x00000001405A5060
};

// A counted object destroyed in place and freed through the free hook on its last release.
struct Counted_140F52A20
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct CountedRef_140F52A20
{
    Counted_140F52A20* pCounted;

    ~CountedRef_140F52A20()
    {
        Counted_140F52A20* p = pCounted;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            FreeMemory_140F52A20(p);
        }
    }
};

struct Object_140F52A20
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    CountedRef_140F52A20 tCounted;          // 0x18
    SharedRef_00000001405A5060 aRefs[4];    // 0x20

    ~Object_140F52A20()
    {
        pVtbl = g_00000001416CC788;
    }
};

// Scalar deleting destructor: drops the four shared references and the counted object, then frees itself when
// asked (bit 0) through the engine allocator.
// 0x0000000140F52A20
Object_140F52A20* sub_0000000140F52A20(Object_140F52A20* pThis, unsigned int nFlags)
{
    pThis->~Object_140F52A20();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
