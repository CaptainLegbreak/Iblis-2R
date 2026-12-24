extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees through the installed hook, or the default free when none is installed.
inline void Free_140EF3E10(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
extern const char g_00000001416C4520[];   // 0x00000001416C4520

struct Shared_140EF3E10
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};

struct Base_140EF3E10
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x08];                     // 0x18

    ~Base_140EF3E10()
    {
        pVtbl = g_0000000141668FC0;
        sub_000000014077BBD0(tMember);
    }
};

struct Object_140EF3E10 : Base_140EF3E10
{
    char _unk0x20[0x30];
    Shared_140EF3E10* pShared;              // 0x50
    void* pSecond;                          // 0x58
    char _unk0x60[0x08];
    void* pFirst;                           // 0x68

    ~Object_140EF3E10();
};

// Destructor: frees both buffers, drops the shared object's reference, then runs the base destructor.
// 0x0000000140EF3E10
Object_140EF3E10::~Object_140EF3E10()
{
    pVtbl = g_00000001416C4520;
    if (pFirst)
    {
        Free_140EF3E10(pFirst);
        pFirst = nullptr;
    }
    if (pSecond)
    {
        Free_140EF3E10(pSecond);
        pSecond = nullptr;
    }
    Shared_140EF3E10* pRef = pShared;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Destroy();
}
