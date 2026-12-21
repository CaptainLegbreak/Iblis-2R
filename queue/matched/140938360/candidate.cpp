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
struct Object_1409C94B0;
void sub_00000001409CF560(Object_1409C94B0* pThis);   // 0x00000001409CF560

extern const char g_000000014175D2B0[];   // 0x000000014175D2B0
extern const char g_000000014175DC70[];   // 0x000000014175DC70
extern const char g_000000014175CFD0[];   // 0x000000014175CFD0

// An object with two bases: an interface at the front and an Object_1409C94B0 at 0x08.
struct Object_14093C610
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x1f0];
    void* pBuffer200;                       // 0x200
    char unk0x208[0x68];
    void* pBuffer270;                       // 0x270
    char unk0x278[0x8];
    char tSharedArray[0x10];                // 0x280
    Shared_0000000140614050* pShared;       // 0x290
    char unk0x298[0x10];
    char tInput[0x48];                      // 0x2A8

    ~Object_14093C610();
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x0000000140938360
Object_14093C610::~Object_14093C610()
{
    pVtbl = g_000000014175D2B0;
    pBaseVtbl = g_000000014175DC70;
    sub_000000014093CB20((Object_14093CB20*)tInput);
    Shared_0000000140614050* pLast = pShared;
    if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
    {
        pLast->Destroy(0);
        Free_140937710(pLast);
    }
    sub_00000001407E8880(tSharedArray);
    if (pBuffer270)
    {
        Free_140937710(pBuffer270);
        pBuffer270 = 0;
    }
    if (pBuffer200)
    {
        Free_140937710(pBuffer200);
        pBuffer200 = 0;
    }
    sub_00000001409CF560((Object_1409C94B0*)&pBaseVtbl);
    pVtbl = g_000000014175CFD0;
}
