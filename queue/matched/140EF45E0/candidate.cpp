extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Frees through the installed hook, or the default free when none is installed.
inline void Free_140EF45E0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
extern const char g_00000001416C4580[];   // 0x00000001416C4580

struct Shared_140EF45E0
{
    virtual ~Shared_140EF45E0();
    long volatile nRefs;                    // 0x08
};

struct SharedRef_140EF45E0
{
    Shared_140EF45E0* pShared;

    ~SharedRef_140EF45E0()
    {
        Shared_140EF45E0* pRef = pShared;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        {
            pRef->~Shared_140EF45E0();
            Free_140EF45E0(pRef);
        }
    }
};

struct Member_140778900
{
    char aData[0x10];

    ~Member_140778900();   // 0x0000000140778900
};

struct Base_140EF45E0
{
    const void* pVtbl;                      // 0x00
    char _unk0x08[0x10];
    char tMember[0x08];                     // 0x18

    ~Base_140EF45E0()
    {
        pVtbl = g_0000000141668FC0;
        sub_000000014077BBD0(tMember);
    }
};

struct Object_140EF45E0 : Base_140EF45E0
{
    char _unk0x20[0x30];
    SharedRef_140EF45E0 tShared;            // 0x50
    char _unk0x58[0x08];
    Member_140778900 tFirst;                // 0x60
    Member_140778900 tSecond;               // 0x70
    Member_140778900 tThird;                // 0x80
    Member_140778900 tFourth;               // 0x90

    ~Object_140EF45E0();
};

// Destroys the four members, drops the shared object's reference (freeing it on the last one), then the base.
// 0x0000000140EF45E0
Object_140EF45E0::~Object_140EF45E0()
{
    pVtbl = g_00000001416C4580;
}
