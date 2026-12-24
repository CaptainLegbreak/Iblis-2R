extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void* sub_0000000140948B50(void* pThis);   // 0x0000000140948B50
void sub_000000014094E330(void* pOwner, unsigned long long nKey);   // 0x000000014094E330
struct Object_140944700;
void sub_0000000140940BC0(Object_140944700* pObject);   // 0x0000000140940BC0
extern const char g_00000001416743F8[];   // 0x00000001416743F8

inline void Free_140948860(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_140948860
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140948860
{
    Shared_140948860* p;
    ~Ref_140948860()
    {
        Shared_140948860* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140948860(pShared);
        }
    }
};

struct Object_140948860
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x118];
    Ref_140948860 t120;                     // 0x120
    char unk0x128[0x8];
    Ref_140948860 t130;                     // 0x130
    char unk0x138[0x8];
    Ref_140948860 t140;                     // 0x140
    char unk0x148[0x8];
    Ref_140948860 t150;                     // 0x150
    char unk0x158[0x8];
    Ref_140948860 t160;                     // 0x160
    Ref_140948860 t168;                     // 0x168
    Ref_140948860 t170;                     // 0x170
    Ref_140948860 t178;                     // 0x178
    char unk0x180[0x10];
    Ref_140948860 t190;                     // 0x190
    Ref_140948860 t198;                     // 0x198
    char unk0x1A0[0x8];
    Ref_140948860 t1A8;                     // 0x1A8
    char unk0x1B0[0x10];
    unsigned long long nRegistration;       // 0x1C0
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140948860
void sub_0000000140948860(Object_140948860* pThis)
{
    pThis->pVtbl = g_00000001416743F8;
    if (pThis->nRegistration)
    {
        sub_000000014094E330(pThis, (unsigned long long)sub_0000000140948B50(pThis));
        pThis->nRegistration = 0;
    }
    pThis->t1A8.~Ref_140948860();
    pThis->t198.~Ref_140948860();
    pThis->t190.~Ref_140948860();
    pThis->t178.~Ref_140948860();
    pThis->t170.~Ref_140948860();
    pThis->t168.~Ref_140948860();
    pThis->t160.~Ref_140948860();
    pThis->t150.~Ref_140948860();
    pThis->t140.~Ref_140948860();
    pThis->t130.~Ref_140948860();
    pThis->t120.~Ref_140948860();
    sub_0000000140940BC0((Object_140944700*)pThis);
}
