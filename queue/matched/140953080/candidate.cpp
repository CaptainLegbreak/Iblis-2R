// 0x0000000140953080  returns a flag read from a shared reference-counted block, or the object's own flag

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
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278

// 0x0000000140953080
bool sub_0000000140953080(Owner_140953080* pOwner)
{
    Shared_140953080* pShared = pOwner->pShared;
    if (pShared)
    {
        _InterlockedIncrement(&pShared->nRefCount);
        bool bResult = (pShared->nFlags >> 31) == 0;
        if (_InterlockedExchangeAdd(&pShared->nRefCount, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
        return bResult;
    }
    return pOwner->bFlag;
}
