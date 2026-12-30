// Starts a new pending request: resets the selection state, allocates and fills the 0x5D0-byte request record with
// the caller's values and the next sequence number, makes it the pending one and adds it to the object map.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma function(memset)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0

struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern int g_00000001418E5488;   // 0x00000001418E5488
extern int g_00000001418E518C;   // 0x00000001418E518C
extern unsigned int g_0000000141DD2314;   // 0x0000000141DD2314
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
extern int g_00000001418F81DC;   // 0x00000001418F81DC
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58

struct Request_140164DD0
{
    int nArg5;                              // 0x00
    int nOne;                               // 0x04
    bool bFlag;                             // 0x08
    int nSequence;                          // 0x0C
    int nArg1;                              // 0x10
    int nArg2;                              // 0x14
    union { void* pNull; struct { int n18; int n1C; }; }; // 0x18
    void* pArg3;                            // 0x20
    void* pArg4;                            // 0x28
    unsigned char aRest[0x5D0 - 0x30];      // 0x30
};

typedef void* (*AllocFn)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static __forceinline void ResetMouseState()
{
    const unsigned int nIndex = g_0000000141DD2314;
    g_00000001418E5488 = 0x10;
    g_00000001418E518C = 0x10;
    g_0000000141DD2378 = 0;
    g_0000000141DD2370 = 0;
    g_0000000141DCF2EE = 0;
    g_0000000141DCF2EF = 0;
    g_0000000141D22FE1[nIndex].bActive = 0;
    sub_00000001400E98D0(nIndex);
}
static __forceinline void* Allocate(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn pfAlloc = (AllocFn)(*(void***)pAllocator)[1];
    return pfAlloc(pAllocator, nSize, 0x10);
}
static __forceinline void Announce(void* ppRequest) { sub_000000014014ED20(g_0000000141E076B0, nullptr, (unsigned long long*)ppRequest); }
static __forceinline Request_140164DD0* Start(int nArg1, int nArg2, void* pArg3, void* pArg4, const int& nArg5, int nArg6)
{
    ResetMouseState();
    Request_140164DD0* pActive = (Request_140164DD0*)Allocate(sizeof(Request_140164DD0));
    Request_140164DD0* const pRequest = pActive;
    memset(pRequest, 0, sizeof(*pRequest));
    pRequest->pNull = nullptr;
    pRequest->bFlag = false;
    pRequest->nSequence = g_00000001418F81DC;
    pRequest->pArg3 = pArg3;
    pRequest->pArg4 = pArg4;
    pRequest->nArg5 = nArg5;
    pRequest->nOne = nArg6;
    pRequest->nArg1 = nArg1;
    pRequest->nArg2 = nArg2;
    g_0000000141DEBE58 = pRequest;
    Announce(&pActive);
    ++g_00000001418F81DC;
    return pActive;
}

// 0x0000000140164DD0
Request_140164DD0* sub_0000000140164DD0(int nArg1, int nArg2, void* pArg3, void* pArg4, int nArg5)
{
    return Start(nArg1, nArg2, pArg3, pArg4, nArg5, 1);
}
