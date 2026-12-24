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

struct Object_1408CB2B0;
void sub_00000001408CB2B0(Object_1408CB2B0* pObject);   // 0x00000001408CB2B0
void sub_0000000140777760(void* pThis);   // 0x0000000140777760
struct Object_14095EA00;
struct Object_14095EA00
{
    ~Object_14095EA00();   // 0x000000014095EA00
};

extern const char g_0000000141670840[];   // 0x0000000141670840
extern const char g_0000000141670B70[];   // 0x0000000141670B70
extern const char g_0000000141670118[];   // 0x0000000141670118

// An object with two bases: an interface at the front and an Object_14095EA00 at 0x08.
struct Object_1408CAD40
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x4b0];
    void* pBuffer4C0;                       // 0x4C0
    char unk0x4c8[0x68];
    void* pBuffer530;                       // 0x530
    char unk0x538[0x8];
    char tSharedArray[0x10];                // 0x540
    Shared_00000001405A5060* pShared;       // 0x550
    char unk0x558[0x10];
    char tInput[0x48];                      // 0x568

    ~Object_1408CAD40();
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x00000001408C64E0
Object_1408CAD40::~Object_1408CAD40()
{
    pVtbl = g_0000000141670840;
    pBaseVtbl = g_0000000141670B70;
    sub_00000001408CB2B0((Object_1408CB2B0*)tInput);
    Shared_00000001405A5060* pLast = pShared;
    if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
    {
        pLast->Destroy(0);
        Free_1408C5EA0(pLast);
    }
    sub_0000000140777760(tSharedArray);
    if (pBuffer530)
    {
        Free_1408C5EA0(pBuffer530);
        pBuffer530 = 0;
    }
    if (pBuffer4C0)
    {
        Free_1408C5EA0(pBuffer4C0);
        pBuffer4C0 = 0;
    }
    ((Object_14095EA00*)&pBaseVtbl)->~Object_14095EA00();
    pVtbl = g_0000000141670118;
}
