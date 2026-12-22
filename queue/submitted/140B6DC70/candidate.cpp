extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Worker_140B6DC70;
int sub_0000000140B6E520(Worker_140B6DC70* pWorker, void* pArg2, bool bArg3, void* pArg4, int nArg5, void* pArg6, void* pArg7);   // 0x0000000140B6E520
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
void sub_0000000140B73E70(int nAttempts, void* pTask);   // 0x0000000140B73E70
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140B73EB0(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140B73EB0
struct Worker_140B6DC70
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50

    int sub_0000000140B6DC70(void* pArg2, bool bArg3, void* pArg4, int nArg5, void* pArg6, void* pArg7);   // 0x0000000140B6DC70
};


// Runs the worker's call; a fault is reported to the filter, which decides whether to wait half a second and call it
// again.
// 0x0000000140B6DC70
int Worker_140B6DC70::sub_0000000140B6DC70(void* pArg2, bool bArg3, void* pArg4, int nArg5, void* pArg6, void* pArg7)
{
    int nAttempts = 0;
    int nResult = 0;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            nResult = sub_0000000140B6E520(this, pArg2, bArg3, pArg4, nArg5, pArg6, pArg7);
            sub_0000000140B73E70(nAttempts, pTask);
            break;
        }
        __except (pInfo = (_EXCEPTION_POINTERS*)_exception_info(),
                  sub_0000000140B73EB0(pInfo, pOwner, nKind, ++nAttempts, pTask))
        {
            Sleep(500);
        }
    }
    return nResult;
}
