extern "C" long _InterlockedExchangeAdd(long volatile* p, long v);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417560E8[];   // 0x00000001417560E8
extern const void* const g_00000001417B91B8[];   // 0x00000001417B91B8

inline void Free_140FBB5F0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_140FBB5F0
{
    void* p;
    ~Buffer_140FBB5F0()
    {
        if (p)
        {
            Free_140FBB5F0(p);
            p = 0;
        }
    }
};

struct Shared_140FBB5F0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct Ref_140FBB5F0
{
    Shared_140FBB5F0* p;
    ~Ref_140FBB5F0()
    {
        Shared_140FBB5F0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140FBB5F0(pShared);
        }
    }
};

struct Object_140FBB5F0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x18 - 0x08];
    char t18[0x50 - 0x18];                  // 0x18
    Ref_140FBB5F0 t50;                      // 0x50
    Ref_140FBB5F0 t58;                      // 0x58
    char pad60[8];
    Buffer_140FBB5F0 t68;                   // 0x68
    char pad70[8];
    Buffer_140FBB5F0 t78;                   // 0x78
    char pad80[8];
    Buffer_140FBB5F0 t88;                   // 0x88
};

// 0x0000000140FBB5F0
void sub_0000000140FBB5F0(Object_140FBB5F0* pThis)
{
    pThis->pVtbl = (const void**)g_00000001417B91B8;
    pThis->t88.~Buffer_140FBB5F0();
    pThis->t78.~Buffer_140FBB5F0();
    pThis->t68.~Buffer_140FBB5F0();
    pThis->t58.~Ref_140FBB5F0();
    pThis->t50.~Ref_140FBB5F0();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->t18);
}
