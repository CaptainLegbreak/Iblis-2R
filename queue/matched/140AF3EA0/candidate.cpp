extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Worker_140AF3E40;
int sub_0000000140AF4E50(Worker_140AF3E40* pWorker, void* pArg);   // 0x0000000140AF4E50
void sub_0000000140AF9F00(int nAttempts, void* pTask);   // 0x0000000140AF9F00
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140AF9F40(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140AF9F40
struct Worker_140AF3E40
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50
    char pad54[0x14];
    int* pState;                            // 0x68

    int sub_0000000140AF3EA0(void* pArg);   // 0x0000000140AF3EA0
};


// Runs the worker's step; a fault is reported to the filter, which decides whether to wait half a second and run it again.
// 0x0000000140AF3EA0
int Worker_140AF3E40::sub_0000000140AF3EA0(void* pArg)
{
    int nAttempts = 0;
    int nResult;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            nResult = sub_0000000140AF4E50(this, pArg);
            sub_0000000140AF9F00(nAttempts, pTask);
            break;
        }
        __except (pInfo = (_EXCEPTION_POINTERS*)_exception_info(),
                  sub_0000000140AF9F40(pInfo, pOwner, nKind, ++nAttempts, pTask))
        {
            Sleep(500);
        }
    }

    return nResult;
}
