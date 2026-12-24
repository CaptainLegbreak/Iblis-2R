extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_00000001405A5060
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;             // 0x08
};

struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;   // 0x00

    SharedRef_00000001405A5060(const SharedRef_00000001405A5060& tOther);
    ~SharedRef_00000001405A5060()
    {
        Shared_00000001405A5060* p = pShared;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

// Move assignment: takes the other's object, then drops the one it held.
// 0x0000000140F23D90
SharedRef_00000001405A5060* sub_0000000140F23D90(SharedRef_00000001405A5060* pThis, SharedRef_00000001405A5060* pOther)
{
    Shared_00000001405A5060* pOld = pThis->pShared;
    pThis->pShared = pOther->pShared;
    pOther->pShared = pOld;
    if (pOld)
    {
        pOther->pShared = nullptr;
        if (_InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    return pThis;
}
