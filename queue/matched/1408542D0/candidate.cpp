extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline or on the heap; slot 1 runs it.
struct Held_1408542D0
{
    virtual void Destroy(unsigned int nFlags);
    virtual bool Run();
};

__forceinline Held_1408542D0* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_1408542D0*)(pTagged->nValue & ~1ull) : (Held_1408542D0*)pTagged;
}

// A job built from the owner's settings: the callable in a tagged slot, then its captured state.
struct Job_1408542D0
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aState[0x108];        // 0x08
};
void sub_0000000140853230(Job_1408542D0* pJob, void* pSource);   // 0x0000000140853230

extern long g_0000000142069A54;   // 0x0000000142069A54

struct Object_1408542D0
{
    char aPad00[8];
    char aSource[8];   // 0x08
};

// Builds the job, runs it, drops the pending count, then destroys the job; returns what the job returned.
// 0x00000001408542D0
bool sub_00000001408542D0(Object_1408542D0* pThis)
{
    Job_1408542D0 tJob;
    sub_0000000140853230(&tJob, pThis->aSource);
    bool bResult = GetHeld(&tJob.tTagged)->Run();
    _InterlockedExchangeAdd(&g_0000000142069A54, -1);
    Held_1408542D0* pHeld = GetHeld(&tJob.tTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(&tJob.tTagged);
    }
    return bResult;
}
