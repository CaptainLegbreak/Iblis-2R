// Runs the worker call under a fault guard; a fault is reported to the filter, which decides whether to wait half a
// second and run it again.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Worker_140B6DB70;
void sub_0000000140B73E70(int nAttempts, void* pTask);   // 0x0000000140B73E70
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140B73EB0(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140B73EB0
int sub_0000000140B6E360(Worker_140B6DB70* pWorker, void* pArg1, void* nArg2, void* nArg3, void* pArg4);   // 0x0000000140B6E360
struct Worker_140B6DB70
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50

    int sub_0000000140B6DB70(void* pArg1, void* nArg2, void* nArg3, void* pArg4);   // 0x0000000140B6DB70
};


// 0x0000000140B6DB70
int Worker_140B6DB70::sub_0000000140B6DB70(void* pArg1, void* nArg2, void* nArg3, void* pArg4)
{
    int nAttempts = 0;
    int nResult;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            nResult = sub_0000000140B6E360(this, pArg1, nArg2, nArg3, pArg4);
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
