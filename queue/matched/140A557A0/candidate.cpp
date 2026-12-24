extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchange)

struct InitOnce_0000000140A557A0
{
    long volatile nState;                   // 0x00
    int nErrCode;                           // 0x04
};

bool sub_0000000140A68AA0(InitOnce_0000000140A557A0* pOnce);   // 0x0000000140A68AA0
// iblis: differs the pre-init helper only reads the state word at +0; this caller's once-record keeps its error code at +4
void sub_0000000140A554C0(int* pStatus);   // 0x0000000140A554C0

extern InitOnce_0000000140A557A0 g_0000000141E36AB0;   // 0x0000000141E36AB0
// iblis: differs state word at +0 and error code at +4 (0x141E36AB4) form one once-record here
extern void* g_0000000141E36AC0;   // 0x0000000141E36AC0

// ICU-style lazy getter: runs the one-time init, copies its error back, and returns the shared instance.
// 0x0000000140A557A0
void* sub_0000000140A557A0(int* pStatus)
{
    if (*pStatus > 0)
        return nullptr;
    if (_InterlockedCompareExchange(&g_0000000141E36AB0.nState, 0, 0) != 2 && sub_0000000140A68AA0(&g_0000000141E36AB0))
    {
        sub_0000000140A554C0(pStatus);
        g_0000000141E36AB0.nErrCode = *pStatus;
        _InterlockedExchange(&g_0000000141E36AB0.nState, 2);
    }
    else if (g_0000000141E36AB0.nErrCode > 0)
    {
        *pStatus = g_0000000141E36AB0.nErrCode;
    }
    return g_0000000141E36AC0;
}
