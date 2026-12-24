extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

__forceinline void Free_1408C5EA0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Object_1408CB340;
void sub_00000001408CB340(Object_1408CB340* pObject);   // 0x00000001408CB340
void sub_0000000140777760(void* pThis);   // 0x0000000140777760
struct Object_1409568A0;
void sub_000000014095C950(Object_1409568A0* pThis);   // 0x000000014095C950

extern const char g_0000000141670028[];   // 0x0000000141670028
extern const char g_0000000141670D70[];   // 0x0000000141670D70
extern const char g_0000000141670118[];   // 0x0000000141670118

// An object with two bases: an interface at the front and an Object_1409568A0 at 0x08.
struct Object_1408CAFA0
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x1f0];
    void* pBuffer200;                       // 0x200
    char unk0x208[0x68];
    void* pBuffer270;                       // 0x270
    char unk0x278[0x8];
    char tSharedArray[0x10];                // 0x280
    Shared_00000001405A5060* pShared;       // 0x290
    char unk0x298[0x10];
    char tInput[0x48];                      // 0x2A8

    ~Object_1408CAFA0();
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x00000001408C7DC0
Object_1408CAFA0::~Object_1408CAFA0()
{
    pVtbl = g_0000000141670028;
    pBaseVtbl = g_0000000141670D70;
    sub_00000001408CB340((Object_1408CB340*)tInput);
    Shared_00000001405A5060* pLast = pShared;
    if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
    {
        pLast->Destroy(0);
        Free_1408C5EA0(pLast);
    }
    sub_0000000140777760(tSharedArray);
    if (pBuffer270)
    {
        Free_1408C5EA0(pBuffer270);
        pBuffer270 = 0;
    }
    if (pBuffer200)
    {
        Free_1408C5EA0(pBuffer200);
        pBuffer200 = 0;
    }
    sub_000000014095C950((Object_1409568A0*)&pBaseVtbl);
    pVtbl = g_0000000141670118;
}
