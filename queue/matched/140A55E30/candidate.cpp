extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchange)

struct InitOnce_0000000140A55E30
{
    long volatile nState;                   // 0x00
    int nErrCode;                           // 0x04
};

bool sub_0000000140A68AA0(InitOnce_0000000140A55E30* pOnce);   // 0x0000000140A68AA0
// iblis: differs the pre-init helper only reads the state word at +0; this caller's once-record keeps its error code at +4
void sub_0000000140A55DD0(void* pContext);   // 0x0000000140A55DD0

extern InitOnce_0000000140A55E30 g_0000000141E36B08;   // 0x0000000141E36B08

// ICU-style one-time init: runs it once and copies its error back to later callers.
// 0x0000000140A55E30
void sub_0000000140A55E30(int* pStatus)
{
    if (*pStatus > 0)
        return;
    if (_InterlockedCompareExchange(&g_0000000141E36B08.nState, 0, 0) != 2 && sub_0000000140A68AA0(&g_0000000141E36B08))
    {
        sub_0000000140A55DD0(pStatus);
        g_0000000141E36B08.nErrCode = *pStatus;
        _InterlockedExchange(&g_0000000141E36B08.nState, 2);
    }
    else if (g_0000000141E36B08.nErrCode > 0)
    {
        *pStatus = g_0000000141E36B08.nErrCode;
    }
}
