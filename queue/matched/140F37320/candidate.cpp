extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
extern const void* const g_00000001416CBB58[];   // 0x00000001416CBB58

inline void Free_140F37320(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_140F37320
{
    void* p;
    ~Buffer_140F37320()
    {
        if (p)
        {
            Free_140F37320(p);
            p = 0;
        }
    }
};

struct Shared_140F37320
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct Ref_140F37320
{
    Shared_140F37320* p;
    ~Ref_140F37320()
    {
        Shared_140F37320* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F37320(pShared);
        }
    }
};

struct Object_140F37320
{
    const void* pVtbl;                      // 0x00
    char pad08[0x18 - 0x08];
    char t18[0x50 - 0x18];                  // 0x18
    Ref_140F37320 t50;                      // 0x50
    Ref_140F37320 t58;                      // 0x58
    char pad60[8];
    Buffer_140F37320 t68;                   // 0x68
    char pad70[8];
    Buffer_140F37320 t78;                   // 0x78
    char pad80[8];
    Buffer_140F37320 t88;                   // 0x88
};

// 0x0000000140F37320
void sub_0000000140F37320(Object_140F37320* pThis)
{
    pThis->pVtbl = (const void**)g_00000001416CBB58;
    pThis->t88.~Buffer_140F37320();
    pThis->t78.~Buffer_140F37320();
    pThis->t68.~Buffer_140F37320();
    pThis->t58.~Ref_140F37320();
    pThis->t50.~Ref_140F37320();
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->t18);
}
