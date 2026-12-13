extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Worker_140B6DDB0
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50
    char pad54[0x14];
    int* pState;                            // 0x68
};

void sub_0000000140B73E70(int nAttempts, void* pTask);   // 0x0000000140B73E70
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140B73EB0(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140B73EB0

// Reads whether the worker's state is set; a fault is reported to the filter, which decides whether to wait half a
// second and read it again.
// 0x0000000140B6DDB0
bool sub_0000000140B6DDB0(Worker_140B6DDB0* pWorker)
{
    int nAttempts = 0;
    bool bResult;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            if (!pWorker->pState)
                bResult = false;
            else
                bResult = *pWorker->pState != 0;
            sub_0000000140B73E70(nAttempts, pWorker->pTask);
            break;
        }
        __except (pInfo = (_EXCEPTION_POINTERS*)_exception_info(),
                  sub_0000000140B73EB0(pInfo, pWorker->pOwner, pWorker->nKind, ++nAttempts, pWorker->pTask))
        {
            Sleep(500);
        }
    }

    return bResult;
}
