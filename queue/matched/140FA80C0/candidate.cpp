extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_0000000140614050
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;             // 0x08
};

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;   // 0x00

    SharedRef_0000000140614050(const SharedRef_0000000140614050& tOther);
    ~SharedRef_0000000140614050()
    {
        Shared_0000000140614050* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

// Move assignment: takes the other's object, then drops the one it held.
// 0x0000000140FA80C0
SharedRef_0000000140614050* sub_0000000140FA80C0(SharedRef_0000000140614050* pThis, SharedRef_0000000140614050* pOther)
{
    Shared_0000000140614050* pOld = pThis->pShared;
    pThis->pShared = pOther->pShared;
    pOther->pShared = pOld;
    if (pOld)
    {
        pOther->pShared = nullptr;
        if (_InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
    return pThis;
}
