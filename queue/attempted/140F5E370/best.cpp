extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50

inline void* Allocate_140F5E370(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

extern const char g_00000001416CF058[];   // 0x00000001416CF058
extern const char g_00000001416CCB38[];   // 0x00000001416CCB38

struct Source_140F5E370
{
    const void* pVtbl;                  // 0x000
    long volatile nRefs;                // 0x008
    char a00C[0x1B4];
    bool b1C0;                          // 0x1C0
    bool b1C1;                          // 0x1C1
    bool b1C2;                          // 0x1C2
};

// A reference-counted task: the owner, the source (referenced) and two values.
struct TaskBase_140F5E370
{
    const void* pVtbl;                  // 0x00
    long volatile nRefs;                // 0x08
    long volatile nWeak;                // 0x0C
    TaskBase_140F5E370* pSelf;          // 0x10
    void* pOwner;                       // 0x18
    Source_140F5E370* pSource;          // 0x20
    int nFirst;                         // 0x28
    int nSecond;                        // 0x2C

    TaskBase_140F5E370(void* pOwnerIn, Source_140F5E370* pSourceIn, int nFirstIn, int nSecondIn)
    {
        nRefs = 0;
        nWeak = 0;
        pVtbl = g_00000001416CF058;
        pSelf = this;
        pOwner = pOwnerIn;
        pSource = pSourceIn;
        if (pSourceIn)
            _InterlockedIncrement(&pSourceIn->nRefs);
        nFirst = nFirstIn;
        nSecond = nSecondIn;
    }
};

// The derived task copies three flags from the source.
struct Task_140F5E370 : TaskBase_140F5E370
{
    void* p30;                          // 0x30
    bool b38;                           // 0x38
    bool b39;                           // 0x39
    bool b3A;                           // 0x3A
    char a3B[5];
    void* p40;                          // 0x40

    Task_140F5E370(void* pOwnerIn, Source_140F5E370* pSourceIn, int nFirstIn, int nSecondIn)
        : TaskBase_140F5E370(pOwnerIn, pSourceIn, nFirstIn, nSecondIn), p30(nullptr), b38(false), b39(false), b3A(false), p40(nullptr)
    {
        pVtbl = g_00000001416CCB38;
        if (pSource)
        {
            b38 = pSource->b1C1;
            b39 = pSource->b1C0;
            b3A = pSource->b1C2;
        }
    }
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
};

struct TaskRef_140F5E370
{
    Task_140F5E370* p;
};

// Creates a task and returns a reference to it (empty when the allocation fails).
// 0x0000000140F5E370
TaskRef_140F5E370* sub_0000000140F5E370(TaskRef_140F5E370* pResult, void* pOwner, Source_140F5E370* pSource, int nFirst, int nSecond)
{
    void* pMemory = Allocate_140F5E370(sizeof(Task_140F5E370), 8);
    Task_140F5E370* pTask = pMemory ? new (pMemory) Task_140F5E370(pOwner, pSource, nFirst, nSecond) : nullptr;
    pResult->p = pTask;
    if (pTask)
        _InterlockedIncrement(&pTask->nRefs);
    return pResult;
}
