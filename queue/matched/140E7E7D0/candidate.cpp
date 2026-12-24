extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_00000001416C2600[];   // 0x00000001416C2600
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void Free_140E7E7D0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_140E7E7D0
{
    void* p;
    ~Buffer_140E7E7D0()
    {
        if (p)
        {
            Free_140E7E7D0(p);
            p = 0;
        }
    }
};

struct Shared_140E7E7D0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140E7E7D0
{
    Shared_140E7E7D0* p;
    ~Ref_140E7E7D0()
    {
        Shared_140E7E7D0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140E7E7D0(pShared);
        }
    }
};

// A counted object that frees itself.
struct Resource_140E7E7D0
{
    virtual void Slot0();
    virtual void Free();
    long volatile nRefs;                    // 0x08
};
struct Counted_140E7E7D0
{
    Resource_140E7E7D0* p;
    ~Counted_140E7E7D0()
    {
        Resource_140E7E7D0* pResource = p;
        if (pResource && _InterlockedExchangeAdd(&pResource->nRefs, -1) == 1)
            pResource->Free();
    }
};

struct Object_140E7E7D0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    char t18[8];                    // 0x18
    char unk0x20[0x30];
    Counted_140E7E7D0 t50;                  // 0x50
    char t58[8];                    // 0x58
    char unk0x60[0x8];
    char t68[8];                    // 0x68
    char unk0x70[0x8];
    Counted_140E7E7D0 t78;                  // 0x78
    char unk0x80[0x38];
    Buffer_140E7E7D0 tB8;                   // 0xB8
    char unk0xC0[0x10];
    Buffer_140E7E7D0 tD0;                   // 0xD0
    char unk0xD8[0x10];
    Buffer_140E7E7D0 tE8;                   // 0xE8
    char unk0xF0[0x10];
    Buffer_140E7E7D0 t100;                  // 0x100
    char unk0x108[0x10];
    Buffer_140E7E7D0 t118;                  // 0x118
    char unk0x120[0x10];
    Buffer_140E7E7D0 t130;                  // 0x130
    char unk0x138[0x18];
    Ref_140E7E7D0 t150;                     // 0x150
    Ref_140E7E7D0 t158;                     // 0x158
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140E7E7D0
void sub_0000000140E7E7D0(Object_140E7E7D0* pThis)
{
    pThis->pVtbl = g_00000001416C2600;
    pThis->t158.~Ref_140E7E7D0();
    pThis->t150.~Ref_140E7E7D0();
    pThis->t130.~Buffer_140E7E7D0();
    pThis->t118.~Buffer_140E7E7D0();
    pThis->t100.~Buffer_140E7E7D0();
    pThis->tE8.~Buffer_140E7E7D0();
    pThis->tD0.~Buffer_140E7E7D0();
    pThis->tB8.~Buffer_140E7E7D0();
    pThis->t78.~Counted_140E7E7D0();
    sub_0000000140778900((RefArray_140778900*)pThis->t68);
    sub_0000000140778900((RefArray_140778900*)pThis->t58);
    pThis->t50.~Counted_140E7E7D0();
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->t18);
}
