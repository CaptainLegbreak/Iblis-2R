extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

struct Shared_141549E50
{
    virtual void* Destroy(unsigned int nFlags);
    long volatile nRefs;                    // 0x08
};

extern Shared_141549E50* g_0000000141DCC910;   // 0x0000000141DCC910

// Stores pObject in the global reference at 0x141DCC910 (taking a reference, dropping the old one) and returns the
// global. The first argument is the global itself, which the original build specialised away and never reads.
// 0x0000000140FBDDF0
Shared_141549E50** sub_0000000140FBDDF0(void* pUnused, Shared_141549E50* pObject)
{
    if (pObject != g_0000000141DCC910)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefs);
        Shared_141549E50* pOld = g_0000000141DCC910;
        g_0000000141DCC910 = pObject;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
    return &g_0000000141DCC910;
}
