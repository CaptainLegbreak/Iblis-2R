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
struct Object_140952E20;
struct Object_140952E20
{
    ~Object_140952E20();   // 0x0000000140952E20
};

extern const char g_00000001416700B8[];   // 0x00000001416700B8
extern const char g_0000000141670C98[];   // 0x0000000141670C98
extern const char g_0000000141670118[];   // 0x0000000141670118

// An object with two bases: an interface at the front and an Object_140952E20 at 0x08.
struct Object_1408CB190
{
    const void* pVtbl;                      // 0x000
    const void* pBaseVtbl;                  // 0x008
    char unk0x010[0x390];
    void* pBuffer3A0;                       // 0x3A0
    char unk0x3a8[0x68];
    void* pBuffer410;                       // 0x410
    char unk0x418[0x8];
    char tSharedArray[0x10];                // 0x420
    Shared_00000001405A5060* pShared;       // 0x430
    char unk0x438[0x10];
    char tInput[0x48];                      // 0x448

    ~Object_1408CB190();
};

// The destructor: destroys the members from last to first, then the two bases.
// 0x00000001408C99B0
Object_1408CB190::~Object_1408CB190()
{
    pVtbl = g_00000001416700B8;
    pBaseVtbl = g_0000000141670C98;
    sub_00000001408CB2B0((Object_1408CB2B0*)tInput);
    Shared_00000001405A5060* pLast = pShared;
    if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
    {
        pLast->Destroy(0);
        Free_1408C5EA0(pLast);
    }
    sub_0000000140777760(tSharedArray);
    if (pBuffer410)
    {
        Free_1408C5EA0(pBuffer410);
        pBuffer410 = 0;
    }
    if (pBuffer3A0)
    {
        Free_1408C5EA0(pBuffer3A0);
        pBuffer3A0 = 0;
    }
    ((Object_140952E20*)&pBaseVtbl)->~Object_140952E20();
    pVtbl = g_0000000141670118;
}
