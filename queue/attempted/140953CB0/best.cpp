extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nValue);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Shared_140953080
{
    virtual void Destroy(int nFlags);
    long volatile nRefCount;                         // +0x08
    char aUnk0C[0x2C];
    unsigned int nFlags;                             // +0x38
};

struct Owner_140953080
{
    char aUnk00[0x18];
    Shared_140953080* pShared;                       // +0x18
    char aUnk20[0x10];
    bool bFlag;                                      // +0x30
};

void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
typedef void (*FreeFn_140953080)(void* pMemory, int nFlags);
extern FreeFn_140953080 g_0000000141DE7278;   // 0x0000000141DE7278

bool sub_0000000140953080(Owner_140953080* pOwner);   // 0x0000000140953080
int* sub_0000000140F058C0(Shared_140953080* pShared, int* pId, const void* pName);   // 0x0000000140F058C0
bool sub_0000000140F059B0(Shared_140953080* pShared, int nId, int nKind, void* pOut);   // 0x0000000140F059B0

// A counted hold on the shared block.
struct SharedRef_140953CB0
{
    Shared_140953080* pShared;

    explicit SharedRef_140953CB0(Shared_140953080* p) : pShared(p) { _InterlockedIncrement(&pShared->nRefCount); }
    ~SharedRef_140953CB0()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

struct Key_140953CB0
{
    char aUnk00[0x18];
    char aName[1];                                   // +0x18
};

static __forceinline bool Query_140953CB0(const SharedRef_140953CB0& tRef, Key_140953CB0* const* ppKey, void* pOut)
{
    int nId;
    return sub_0000000140F059B0(tRef.pShared, *sub_0000000140F058C0(tRef.pShared, &nId, (*ppKey)->aName), 0x21, pOut);
}

// Looks the key up in the shared block when the owner allows it, returning whether it was found.
// 0x0000000140953CB0
bool sub_0000000140953CB0(Owner_140953080* pOwner, Key_140953CB0* const* ppKey, void* pOut)
{
    return sub_0000000140953080(pOwner) && pOwner->pShared ? Query_140953CB0(SharedRef_140953CB0(pOwner->pShared), ppKey, pOut) : false;
}
