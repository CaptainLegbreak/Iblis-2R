extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void* sub_000000014093C170(void* pThis);   // 0x000000014093C170
void sub_000000014093FB60(void* pOwner, unsigned long long nKey);   // 0x000000014093FB60
struct Object_140944700;
void sub_0000000140940BC0(Object_140944700* pObject);   // 0x0000000140940BC0
extern const char g_0000000141673E50[];   // 0x0000000141673E50

inline void Free_14093BE80(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_14093BE80
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_14093BE80
{
    Shared_14093BE80* p;
    ~Ref_14093BE80()
    {
        Shared_14093BE80* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_14093BE80(pShared);
        }
    }
};

struct Object_14093BE80
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x118];
    Ref_14093BE80 t120;                     // 0x120
    char unk0x128[0x8];
    Ref_14093BE80 t130;                     // 0x130
    Ref_14093BE80 t138;                     // 0x138
    Ref_14093BE80 t140;                     // 0x140
    char unk0x148[0x8];
    Ref_14093BE80 t150;                     // 0x150
    Ref_14093BE80 t158;                     // 0x158
    Ref_14093BE80 t160;                     // 0x160
    Ref_14093BE80 t168;                     // 0x168
    char unk0x170[0x8];
    Ref_14093BE80 t178;                     // 0x178
    char unk0x180[0x8];
    Ref_14093BE80 t188;                     // 0x188
    Ref_14093BE80 t190;                     // 0x190
    char unk0x198[0x10];
    unsigned long long nRegistration;       // 0x1A8
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x000000014093BE80
void sub_000000014093BE80(Object_14093BE80* pThis)
{
    pThis->pVtbl = g_0000000141673E50;
    if (pThis->nRegistration)
    {
        sub_000000014093FB60(pThis, (unsigned long long)sub_000000014093C170(pThis));
        pThis->nRegistration = 0;
    }
    pThis->t190.~Ref_14093BE80();
    pThis->t188.~Ref_14093BE80();
    pThis->t178.~Ref_14093BE80();
    pThis->t168.~Ref_14093BE80();
    pThis->t160.~Ref_14093BE80();
    pThis->t158.~Ref_14093BE80();
    pThis->t150.~Ref_14093BE80();
    pThis->t140.~Ref_14093BE80();
    pThis->t138.~Ref_14093BE80();
    pThis->t130.~Ref_14093BE80();
    pThis->t120.~Ref_14093BE80();
    sub_0000000140940BC0((Object_140944700*)pThis);
}
