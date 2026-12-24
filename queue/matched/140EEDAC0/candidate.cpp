extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140EEDAC0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pMember);   // 0x0000000140778900
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

extern const char g_00000001416C4188[];   // 0x00000001416C4188
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void ReleaseShared_140EEDAC0(Shared_140EEDAC0* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct Object_140EEDAC0
{
    const void* volatile pVtbl;             // 0x00
    char pad08[0x10];
    char aAt18[1];                          // 0x18
    char pad19[0x37];
    Shared_140EEDAC0* pAt50;                // 0x50
    Shared_140EEDAC0* pAt58;                // 0x58
    char pad60[0x10];
    char aAt70[1];                          // 0x70
};

// Non-deleting destructor partner: destroys the member at 0x70, releases the shared references at 0x58 and 0x50,
// installs the base vtable and runs the base destructor at 0x18.
// 0x0000000140EEDAC0
void sub_0000000140EEDAC0(Object_140EEDAC0* pThis)
{
    pThis->pVtbl = g_00000001416C4188;
    sub_0000000140778900(reinterpret_cast<RefArray_140778900*>(reinterpret_cast<char*>(pThis) + 0x70));
    ReleaseShared_140EEDAC0(pThis->pAt58);
    ReleaseShared_140EEDAC0(pThis->pAt50);
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(reinterpret_cast<char*>(pThis) + 0x18);
}
