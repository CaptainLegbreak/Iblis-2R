extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
extern const char g_00000001416C95D0[];   // 0x00000001416C95D0

inline void Free_140F1A450(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_140F1A450
{
    void* p;
    ~Buffer_140F1A450()
    {
        if (p)
        {
            Free_140F1A450(p);
            p = 0;
        }
    }
};

struct Shared_140F1A450
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct Ref_140F1A450
{
    Shared_140F1A450* p;
    ~Ref_140F1A450()
    {
        Shared_140F1A450* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F1A450(pShared);
        }
    }
};

// A counted object that frees itself.
struct Resource_140F1A450
{
    virtual void Slot0();
    virtual void Free();
    long volatile nRefs;
};
struct Counted_140F1A450
{
    Resource_140F1A450* p;
    ~Counted_140F1A450()
    {
        Resource_140F1A450* pResource = p;
        if (pResource && _InterlockedExchangeAdd(&pResource->nRefs, -1) == 1)
            pResource->Free();
    }
};

struct Object_140F1A450
{
    const void* pVtbl;                      // 0x00
    char pad08[0x18 - 0x08];
    char t18[0x50 - 0x18];                  // 0x18
    Ref_140F1A450 t50;                      // 0x50
    Ref_140F1A450 t58;                      // 0x58
    Ref_140F1A450 t60;                      // 0x60
    char pad68[0x10];
    Counted_140F1A450 t78;                  // 0x78
    char pad80[8];
    Buffer_140F1A450 t88;                   // 0x88
};

struct Self_140F1A450
{
    Object_140F1A450* p;
};

// 0x0000000140F1A450
void sub_0000000140F1A450(Self_140F1A450 tSelf)   // non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
{
    Object_140F1A450* const pThis = tSelf.p;
    pThis->pVtbl = g_00000001416C95D0;
    pThis->t88.~Buffer_140F1A450();
    pThis->t78.~Counted_140F1A450();
    pThis->t60.~Ref_140F1A450();
    pThis->t58.~Ref_140F1A450();
    pThis->t50.~Ref_140F1A450();
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->t18);
}
