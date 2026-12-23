extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

__forceinline void Free_140937710(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Object_14093CB20;
void sub_000000014093CB20(Object_14093CB20* pObject);   // 0x000000014093CB20
void sub_00000001407E8880(void* pThis);   // 0x00000001407E8880
struct Object_1409C3B10;
struct Object_1409C3B10
{
    ~Object_1409C3B10();   // 0x00000001409C3B10
};

extern const char g_000000014175DF58[];   // 0x000000014175DF58
extern const char g_000000014175D268[];   // 0x000000014175D268
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0

// An object with two bases: an interface at the front and an Object_1409C3B10 at 0x08.
struct Object_14093C870
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x498];
    void* pBuffer4A8;                       // 0x4A8
    char unk0x4b0[0x68];
    void* pBuffer518;                       // 0x518
    char unk0x520[0x8];
    char tSharedArray[0x10];                // 0x528
    Shared_0000000140614050* pShared;       // 0x538
    char unk0x540[0x10];
    char tInput[0x48];                      // 0x550

    ~Object_14093C870();
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x0000000140939A80
Object_14093C870::~Object_14093C870()
{
    pVtbl = g_000000014175DF58;
    pBaseVtbl = g_000000014175D268;
    sub_000000014093CB20((Object_14093CB20*)tInput);
    Shared_0000000140614050* pLast = pShared;
    if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
    {
        pLast->Destroy(0);
        Free_140937710(pLast);
    }
    sub_00000001407E8880(tSharedArray);
    if (pBuffer518)
    {
        Free_140937710(pBuffer518);
        pBuffer518 = 0;
    }
    if (pBuffer4A8)
    {
        Free_140937710(pBuffer4A8);
        pBuffer4A8 = 0;
    }
    ((Object_1409C3B10*)&pBaseVtbl)->~Object_1409C3B10();
    pVtbl = g_000000014175CFD0;
}
