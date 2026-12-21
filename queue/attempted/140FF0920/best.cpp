typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70

extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417BA348[];   // 0x00000001417BA348

struct RefCounted_140FF0920
{
    const void* pVtbl;                      // 0x00
    volatile long nRefs;                    // 0x08
};

struct Task_140FF0920
{
    const void* pVtbl;                      // 0x00
    volatile long nRefs;                    // 0x08
    int nWeak;                              // 0x0C
    Task_140FF0920* pSelf;                  // 0x10
    void* pContext;                         // 0x18
    RefCounted_140FF0920* pTarget;          // 0x20
    int nFirst;                             // 0x28
    int nSecond;                            // 0x2C
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
};

struct TaskRef_140FF0920
{
    Task_140FF0920* pTask;
};

inline void* Alloc_140FF0920(unsigned long long nSize)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, 8, 0);
    return sub_00000001407E2F70(nSize, 8, 0);
}

// Creates a task holding the context, a counted reference to the target and two ints, and returns a counted
// reference to it.
// 0x0000000140FF0920
TaskRef_140FF0920* sub_0000000140FF0920(TaskRef_140FF0920* pResult, void* pContext, RefCounted_140FF0920* pTarget, int nFirst, int nSecond)
{
    Task_140FF0920* pTask = (Task_140FF0920*)Alloc_140FF0920(sizeof(Task_140FF0920));
    if (pTask)
    {
        pTask->nRefs = 0;
        pTask->nWeak = 0;
        pTask->pVtbl = g_00000001417BC638;
        pTask->pSelf = pTask;
        pTask->pContext = pContext;
        pTask->pTarget = pTarget;
        if (pTarget)
            _InterlockedIncrement(&pTarget->nRefs);
        pTask->nSecond = nSecond;
        pTask->nFirst = nFirst;
        pTask->pVtbl = g_00000001417BA348;
        pTask->p30 = nullptr;
        pTask->p38 = nullptr;
        pTask->p40 = nullptr;
        pResult->pTask = pTask;
        _InterlockedIncrement(&pTask->nRefs);
    }
    else
    {
        pResult->pTask = nullptr;
    }
    return pResult;
}
