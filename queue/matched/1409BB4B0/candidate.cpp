extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void* sub_00000001409BB7A0(void* pThis);   // 0x00000001409BB7A0
void sub_00000001409C0F80(void* pOwner, unsigned long long nKey);   // 0x00000001409C0F80
struct Object_1409B7350;
void sub_00000001409B3810(Object_1409B7350* pObject);   // 0x00000001409B3810
extern const char g_0000000141761620[];   // 0x0000000141761620

inline void Free_1409BB4B0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_1409BB4B0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_1409BB4B0
{
    Shared_1409BB4B0* p;
    ~Ref_1409BB4B0()
    {
        Shared_1409BB4B0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_1409BB4B0(pShared);
        }
    }
};

struct Object_1409BB4B0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x118];
    Ref_1409BB4B0 t120;                     // 0x120
    char unk0x128[0x8];
    Ref_1409BB4B0 t130;                     // 0x130
    char unk0x138[0x8];
    Ref_1409BB4B0 t140;                     // 0x140
    char unk0x148[0x8];
    Ref_1409BB4B0 t150;                     // 0x150
    char unk0x158[0x8];
    Ref_1409BB4B0 t160;                     // 0x160
    Ref_1409BB4B0 t168;                     // 0x168
    Ref_1409BB4B0 t170;                     // 0x170
    Ref_1409BB4B0 t178;                     // 0x178
    char unk0x180[0x10];
    Ref_1409BB4B0 t190;                     // 0x190
    Ref_1409BB4B0 t198;                     // 0x198
    char unk0x1A0[0x8];
    Ref_1409BB4B0 t1A8;                     // 0x1A8
    char unk0x1B0[0x10];
    unsigned long long nRegistration;       // 0x1C0
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x00000001409BB4B0
void sub_00000001409BB4B0(Object_1409BB4B0* pThis)
{
    pThis->pVtbl = g_0000000141761620;
    if (pThis->nRegistration)
    {
        sub_00000001409C0F80(pThis, (unsigned long long)sub_00000001409BB7A0(pThis));
        pThis->nRegistration = 0;
    }
    pThis->t1A8.~Ref_1409BB4B0();
    pThis->t198.~Ref_1409BB4B0();
    pThis->t190.~Ref_1409BB4B0();
    pThis->t178.~Ref_1409BB4B0();
    pThis->t170.~Ref_1409BB4B0();
    pThis->t168.~Ref_1409BB4B0();
    pThis->t160.~Ref_1409BB4B0();
    pThis->t150.~Ref_1409BB4B0();
    pThis->t140.~Ref_1409BB4B0();
    pThis->t130.~Ref_1409BB4B0();
    pThis->t120.~Ref_1409BB4B0();
    sub_00000001409B3810((Object_1409B7350*)pThis);
}
