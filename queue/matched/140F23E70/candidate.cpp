extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140F23E70
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;             // 0x08
};

struct Ref_140F23E70
{
    Shared_140F23E70* pShared;       // 0x00

    Ref_140F23E70(Shared_140F23E70* p) : pShared(p)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~Ref_140F23E70()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pShared, 0);
            else
                sub_0000000140771F10(pShared, 0);
        }
    }
};

// Assignment: takes a reference to the new object, stores it, and drops the reference to the old one (destroying
// and freeing it when that was the last).
// 0x0000000140F23E70
Ref_140F23E70* sub_0000000140F23E70(Ref_140F23E70* pThis, Shared_140F23E70* pShared)
{
    if (pShared != pThis->pShared)
    {
        Ref_140F23E70 tNew(pShared);
        Shared_140F23E70* pOld = pThis->pShared;
        pThis->pShared = tNew.pShared;
        tNew.pShared = pOld;
    }
    return pThis;
}
