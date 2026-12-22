// Ported by tools/clone_port.py from the verified 0x0000000140ACFBC0 (sub_0000000140ACFBC0): the same code once relocations are masked.
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchange)

struct InitOnce_0000000140ACFBC0
{
    long volatile nState;                   // 0x00
    int nErrCode;                           // 0x04
};

bool sub_0000000140AE2830(InitOnce_0000000140ACFBC0* pOnce);   // 0x0000000140AE2830
// iblis: differs the pre-init helper only reads the state word at +0; this caller's once-record keeps its error code at +4
void sub_0000000140ADDCC0(void* pContext);   // 0x0000000140ADDCC0

extern InitOnce_0000000140ACFBC0 g_0000000141DEB0A0;   // 0x0000000141DEB0A0
// iblis: differs state word at +0 and error code at +4 (0x141F25D7C) form one once-record here

// ICU-style one-time init: runs it once and copies its error back to later callers.
// 0x0000000140ADDD80
void sub_0000000140ADDD80(int* pStatus)
{
    if (*pStatus > 0)
        return;
    if (_InterlockedCompareExchange(&g_0000000141DEB0A0.nState, 0, 0) != 2 && sub_0000000140AE2830(&g_0000000141DEB0A0))
    {
        sub_0000000140ADDCC0(pStatus);
        g_0000000141DEB0A0.nErrCode = *pStatus;
        _InterlockedExchange(&g_0000000141DEB0A0.nState, 2);
    }
    else if (g_0000000141DEB0A0.nErrCode > 0)
    {
        *pStatus = g_0000000141DEB0A0.nErrCode;
    }
}
