extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object a tagged slot holds, inline or on the heap; slot 1 runs it.
struct Held_1407E3120
{
    virtual void Destroy(unsigned int nFlags);
    virtual bool Run();
};

__forceinline Held_1407E3120* GetHeld(Tagged14005F1C0* pTagged)
{
    return pTagged->bHeap ? (Held_1407E3120*)(pTagged->nValue & ~1ull) : (Held_1407E3120*)pTagged;
}

// A job built from the owner's settings: the callable in a tagged slot, then its captured state.
struct Job_1407E3120
{
    Tagged14005F1C0 tTagged;   // 0x00
    char aState[0x108];        // 0x08
};
void sub_00000001407E2080(Job_1407E3120* pJob, void* pSource);   // 0x00000001407E2080

extern long g_0000000141F7A444;   // 0x0000000141F7A444

struct Object_1407E3120
{
    char aPad00[8];
    char aSource[8];   // 0x08
};

// Builds the job, runs it, drops the pending count, then destroys the job; returns what the job returned.
// 0x00000001407E3120
bool sub_00000001407E3120(Object_1407E3120* pThis)
{
    Job_1407E3120 tJob;
    sub_00000001407E2080(&tJob, pThis->aSource);
    bool bResult = GetHeld(&tJob.tTagged)->Run();
    _InterlockedExchangeAdd(&g_0000000141F7A444, -1);
    Held_1407E3120* pHeld = GetHeld(&tJob.tTagged);
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(&tJob.tTagged);
    }
    return bResult;
}
