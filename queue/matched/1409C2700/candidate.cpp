extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void* sub_00000001409C2890(void* pThis);   // 0x00000001409C2890
void sub_00000001409C4BF0(void* pOwner, unsigned long long nKey);   // 0x00000001409C4BF0
struct Object_1409B7350;
void sub_00000001409B3810(Object_1409B7350* pObject);   // 0x00000001409B3810
extern const char g_0000000141761788[];   // 0x0000000141761788

inline void Free_1409C2700(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_1409C2700
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_1409C2700
{
    Shared_1409C2700* p;
    ~Ref_1409C2700()
    {
        Shared_1409C2700* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_1409C2700(pShared);
        }
    }
};

struct Object_1409C2700
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x118];
    Ref_1409C2700 t120;                     // 0x120
    Ref_1409C2700 t128;                     // 0x128
    Ref_1409C2700 t130;                     // 0x130
    Ref_1409C2700 t138;                     // 0x138
    Ref_1409C2700 t140;                     // 0x140
    char unk0x148[0x10];
    unsigned long long nRegistration;       // 0x158
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x00000001409C2700
void sub_00000001409C2700(Object_1409C2700* pThis)
{
    pThis->pVtbl = g_0000000141761788;
    if (pThis->nRegistration)
    {
        sub_00000001409C4BF0(pThis, (unsigned long long)sub_00000001409C2890(pThis));
        pThis->nRegistration = 0;
    }
    pThis->t140.~Ref_1409C2700();
    pThis->t138.~Ref_1409C2700();
    pThis->t130.~Ref_1409C2700();
    pThis->t128.~Ref_1409C2700();
    pThis->t120.~Ref_1409C2700();
    sub_00000001409B3810((Object_1409B7350*)pThis);
}
