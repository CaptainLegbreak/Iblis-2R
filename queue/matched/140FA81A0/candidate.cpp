extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140FA81A0
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;             // 0x08
};

struct Ref_140FA81A0
{
    Shared_140FA81A0* pShared;       // 0x00

    Ref_140FA81A0(Shared_140FA81A0* p) : pShared(p)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~Ref_140FA81A0()
    {
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pShared, 0);
            else
                sub_00000001407E3030(pShared, 0);
        }
    }
};

// Assignment: takes a reference to the new object, stores it, and drops the reference to the old one (destroying
// and freeing it when that was the last).
// 0x0000000140FA81A0
Ref_140FA81A0* sub_0000000140FA81A0(Ref_140FA81A0* pThis, Shared_140FA81A0* pShared)
{
    if (pShared != pThis->pShared)
    {
        Ref_140FA81A0 tNew(pShared);
        Shared_140FA81A0* pOld = pThis->pShared;
        pThis->pShared = tNew.pShared;
        tNew.pShared = pOld;
    }
    return pThis;
}
