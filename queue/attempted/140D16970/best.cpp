extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140D16970_Range
{
    int nIndex;
    void* pContext;
    long volatile* pPending;
    int nCount;
};

struct sub_0000000140D16970_Job
{
    void* pVtbl;
    sub_0000000140D16970_Range range;
};

void sub_0000000140D15BF0(void* pContext, int nBegin, int nEnd); // 0x0000000140D15BF0

// 0x0000000140D16970
bool sub_0000000140D16970(sub_0000000140D16970_Job* pJob)
{
    sub_0000000140D16970_Range range = pJob->range;
    int nBegin = range.nIndex * range.nCount;
    sub_0000000140D15BF0(range.pContext, nBegin, nBegin + range.nCount);
    _InterlockedExchangeAdd(range.pPending, -1);
    return true;
}
