extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70

inline void* Allocate_140FE2640(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

extern const char g_00000001417BC638[];   // 0x00000001417BC638
extern const char g_00000001417BA1A0[];   // 0x00000001417BA1A0

struct Source_140FE2640
{
    const void* pVtbl;                  // 0x000
    long volatile nRefs;                // 0x008
    char a00C[0x1B4];
    bool b1C0;                          // 0x1C0
    bool b1C1;                          // 0x1C1
    bool b1C2;                          // 0x1C2
};

// A reference-counted task: the owner, the source (referenced) and two values.
struct TaskBase_140FE2640
{
    const void* pVtbl;                  // 0x00
    long volatile nRefs;                // 0x08
    long volatile nWeak;                // 0x0C
    TaskBase_140FE2640* pSelf;          // 0x10
    void* pOwner;                       // 0x18
    Source_140FE2640* pSource;          // 0x20
    int nFirst;                         // 0x28
    int nSecond;                        // 0x2C

    TaskBase_140FE2640(void* pOwnerIn, Source_140FE2640* pSourceIn, int nFirstIn, int nSecondIn)
    {
        nRefs = 0;
        nWeak = 0;
        pVtbl = g_00000001417BC638;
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
struct Task_140FE2640 : TaskBase_140FE2640
{
    void* p30;                          // 0x30
    bool b38;                           // 0x38
    bool b39;                           // 0x39
    bool b3A;                           // 0x3A
    char a3B[5];
    void* p40;                          // 0x40

    Task_140FE2640(void* pOwnerIn, Source_140FE2640* pSourceIn, int nFirstIn, int nSecondIn)
        : TaskBase_140FE2640(pOwnerIn, pSourceIn, nFirstIn, nSecondIn), p30(nullptr), b38(false), b39(false), b3A(false), p40(nullptr)
    {
        pVtbl = g_00000001417BA1A0;
        if (pSource)
        {
            b38 = pSource->b1C1;
            b39 = pSource->b1C0;
            b3A = pSource->b1C2;
        }
    }
    static void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }
};

struct TaskRef_140FE2640
{
    Task_140FE2640* p;
};

// Creates a task and returns a reference to it (empty when the allocation fails).
// 0x0000000140FE2640
TaskRef_140FE2640* sub_0000000140FE2640(TaskRef_140FE2640* pResult, void* pOwner, Source_140FE2640* pSource, int nFirst, int nSecond)
{
    void* pMemory = Allocate_140FE2640(sizeof(Task_140FE2640), 8);
    Task_140FE2640* pTask = pMemory ? new (pMemory) Task_140FE2640(pOwner, pSource, nFirst, nSecond) : nullptr;
    pResult->p = pTask;
    if (pTask)
        _InterlockedIncrement(&pTask->nRefs);
    return pResult;
}
