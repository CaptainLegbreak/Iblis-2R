extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417560E8[];   // 0x00000001417560E8
extern const char g_00000001417B6BC8[];   // 0x00000001417B6BC8

inline void Free_140F9E780(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_140F9E780
{
    void* p;
    ~Buffer_140F9E780()
    {
        if (p)
        {
            Free_140F9E780(p);
            p = 0;
        }
    }
};

struct Shared_140F9E780
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct Ref_140F9E780
{
    Shared_140F9E780* p;
    ~Ref_140F9E780()
    {
        Shared_140F9E780* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F9E780(pShared);
        }
    }
};

// A counted object that frees itself.
struct Resource_140F9E780
{
    virtual void Slot0();
    virtual void Free();
    long volatile nRefs;
};
struct Counted_140F9E780
{
    Resource_140F9E780* p;
    ~Counted_140F9E780()
    {
        Resource_140F9E780* pResource = p;
        if (pResource && _InterlockedExchangeAdd(&pResource->nRefs, -1) == 1)
            pResource->Free();
    }
};

struct Object_140F9E780
{
    const void* pVtbl;                      // 0x00
    char pad08[0x18 - 0x08];
    char t18[0x50 - 0x18];                  // 0x18
    Ref_140F9E780 t50;                      // 0x50
    Ref_140F9E780 t58;                      // 0x58
    Ref_140F9E780 t60;                      // 0x60
    char pad68[0x10];
    Counted_140F9E780 t78;                  // 0x78
    char pad80[8];
    Buffer_140F9E780 t88;                   // 0x88
};

struct Self_140F9E780
{
    Object_140F9E780* p;
};

// 0x0000000140F9E780
void sub_0000000140F9E780(Self_140F9E780 tSelf)   // non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
{
    Object_140F9E780* const pThis = tSelf.p;
    pThis->pVtbl = g_00000001417B6BC8;
    pThis->t88.~Buffer_140F9E780();
    pThis->t78.~Counted_140F9E780();
    pThis->t60.~Ref_140F9E780();
    pThis->t58.~Ref_140F9E780();
    pThis->t50.~Ref_140F9E780();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->t18);
}
