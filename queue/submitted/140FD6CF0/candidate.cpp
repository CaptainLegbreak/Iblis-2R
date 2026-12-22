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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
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
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

inline void FreeMemory_140FD6CF0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

extern const char g_00000001417B9D60[];   // 0x00000001417B9D60

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;

    ~SharedRef_0000000140614050();   // 0x0000000140614050
};

// A counted object destroyed in place and freed through the free hook on its last release.
struct Counted_140FD6CF0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct CountedRef_140FD6CF0
{
    Counted_140FD6CF0* pCounted;

    ~CountedRef_140FD6CF0()
    {
        Counted_140FD6CF0* p = pCounted;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            FreeMemory_140FD6CF0(p);
        }
    }
};

struct Object_140FD6CF0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x10];
    CountedRef_140FD6CF0 tCounted;          // 0x18
    SharedRef_0000000140614050 aRefs[4];    // 0x20

    ~Object_140FD6CF0()
    {
        pVtbl = g_00000001417B9D60;
    }
};

// Scalar deleting destructor: drops the four shared references and the counted object, then frees itself when
// asked (bit 0) through the engine allocator.
// 0x0000000140FD6CF0
Object_140FD6CF0* sub_0000000140FD6CF0(Object_140FD6CF0* pThis, unsigned int nFlags)
{
    pThis->~Object_140FD6CF0();
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
