extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void* sub_000000014094FC40(void* pThis);   // 0x000000014094FC40
void sub_0000000140951FA0(void* pOwner, unsigned long long nKey);   // 0x0000000140951FA0
struct Object_140944700;
void sub_0000000140940BC0(Object_140944700* pObject);   // 0x0000000140940BC0
extern const char g_0000000141674560[];   // 0x0000000141674560

inline void Free_140ECED40(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_140ECED40
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140ECED40
{
    Shared_140ECED40* p;
    ~Ref_140ECED40()
    {
        Shared_140ECED40* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140ECED40(pShared);
        }
    }
};

struct Object_140ECED40
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x118];
    Ref_140ECED40 t120;                     // 0x120
    Ref_140ECED40 t128;                     // 0x128
    Ref_140ECED40 t130;                     // 0x130
    Ref_140ECED40 t138;                     // 0x138
    Ref_140ECED40 t140;                     // 0x140
    char unk0x148[0x10];
    unsigned long long nRegistration;       // 0x158
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140ECED40
void sub_0000000140ECED40(Object_140ECED40* pThis)
{
    pThis->pVtbl = g_0000000141674560;
    if (pThis->nRegistration)
    {
        sub_0000000140951FA0(pThis, (unsigned long long)sub_000000014094FC40(pThis));
        pThis->nRegistration = 0;
    }
    pThis->t140.~Ref_140ECED40();
    pThis->t138.~Ref_140ECED40();
    pThis->t130.~Ref_140ECED40();
    pThis->t128.~Ref_140ECED40();
    pThis->t120.~Ref_140ECED40();
    sub_0000000140940BC0((Object_140944700*)pThis);
}
// attempt 2
