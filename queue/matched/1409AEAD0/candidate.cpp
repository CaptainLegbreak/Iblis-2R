extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void* sub_00000001409AEDC0(void* pThis);   // 0x00000001409AEDC0
void sub_00000001409B27B0(void* pOwner, unsigned long long nKey);   // 0x00000001409B27B0
struct Object_1409B7350;
void sub_00000001409B3810(Object_1409B7350* pObject);   // 0x00000001409B3810
extern const char g_00000001417610F8[];   // 0x00000001417610F8

inline void Free_1409AEAD0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_1409AEAD0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_1409AEAD0
{
    Shared_1409AEAD0* p;
    ~Ref_1409AEAD0()
    {
        Shared_1409AEAD0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_1409AEAD0(pShared);
        }
    }
};

struct Object_1409AEAD0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x118];
    Ref_1409AEAD0 t120;                     // 0x120
    char unk0x128[0x8];
    Ref_1409AEAD0 t130;                     // 0x130
    Ref_1409AEAD0 t138;                     // 0x138
    Ref_1409AEAD0 t140;                     // 0x140
    char unk0x148[0x8];
    Ref_1409AEAD0 t150;                     // 0x150
    Ref_1409AEAD0 t158;                     // 0x158
    Ref_1409AEAD0 t160;                     // 0x160
    Ref_1409AEAD0 t168;                     // 0x168
    char unk0x170[0x8];
    Ref_1409AEAD0 t178;                     // 0x178
    char unk0x180[0x8];
    Ref_1409AEAD0 t188;                     // 0x188
    Ref_1409AEAD0 t190;                     // 0x190
    char unk0x198[0x10];
    unsigned long long nRegistration;       // 0x1A8
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x00000001409AEAD0
void sub_00000001409AEAD0(Object_1409AEAD0* pThis)
{
    pThis->pVtbl = g_00000001417610F8;
    if (pThis->nRegistration)
    {
        sub_00000001409B27B0(pThis, (unsigned long long)sub_00000001409AEDC0(pThis));
        pThis->nRegistration = 0;
    }
    pThis->t190.~Ref_1409AEAD0();
    pThis->t188.~Ref_1409AEAD0();
    pThis->t178.~Ref_1409AEAD0();
    pThis->t168.~Ref_1409AEAD0();
    pThis->t160.~Ref_1409AEAD0();
    pThis->t158.~Ref_1409AEAD0();
    pThis->t150.~Ref_1409AEAD0();
    pThis->t140.~Ref_1409AEAD0();
    pThis->t138.~Ref_1409AEAD0();
    pThis->t130.~Ref_1409AEAD0();
    pThis->t120.~Ref_1409AEAD0();
    sub_00000001409B3810((Object_1409B7350*)pThis);
}
