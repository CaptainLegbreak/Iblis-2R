extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchange)

struct InitOnce_0000000140ACF530
{
    long volatile nState;                   // 0x00
    int nErrCode;                           // 0x04
};

bool sub_0000000140AE2830(InitOnce_0000000140ACF530* pOnce);   // 0x0000000140AE2830
// iblis: differs the pre-init helper only reads the state word at +0; this caller's once-record keeps its error code at +4
void sub_0000000140ACF250(int* pStatus);   // 0x0000000140ACF250

extern InitOnce_0000000140ACF530 g_0000000141F25D20;   // 0x0000000141F25D20
// iblis: differs state word at +0 and error code at +4 (0x141F25D24) form one once-record here
extern void* g_0000000141F25D30;   // 0x0000000141F25D30

// ICU-style lazy getter: runs the one-time init, copies its error back, and returns the shared instance.
// 0x0000000140ACF530
void* sub_0000000140ACF530(int* pStatus)
{
    if (*pStatus > 0)
        return nullptr;
    if (_InterlockedCompareExchange(&g_0000000141F25D20.nState, 0, 0) != 2 && sub_0000000140AE2830(&g_0000000141F25D20))
    {
        sub_0000000140ACF250(pStatus);
        g_0000000141F25D20.nErrCode = *pStatus;
        _InterlockedExchange(&g_0000000141F25D20.nState, 2);
    }
    else if (g_0000000141F25D20.nErrCode > 0)
    {
        *pStatus = g_0000000141F25D20.nErrCode;
    }
    return g_0000000141F25D30;
}
