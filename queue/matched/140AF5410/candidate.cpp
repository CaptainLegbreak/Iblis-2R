extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Worker_140AF5410
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50
};

void sub_0000000140AF5460(Worker_140AF5410* pWorker);   // 0x0000000140AF5460
void sub_0000000140AF9F00(int nAttempts, void* pTask);   // 0x0000000140AF9F00
int sub_0000000140AF9F40(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140AF9F40

// Runs the worker; a fault is reported to the filter, which decides whether to wait half a second and run it again.
// 0x0000000140AF5410
void sub_0000000140AF5410(Worker_140AF5410* pWorker)
{
    int nAttempts = 0;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            sub_0000000140AF5460(pWorker);
            sub_0000000140AF9F00(nAttempts, pWorker->pTask);
            return;
        }
        __except (pInfo = (_EXCEPTION_POINTERS*)_exception_info(),
                  sub_0000000140AF9F40(pInfo, pWorker->pOwner, pWorker->nKind, ++nAttempts, pWorker->pTask))
        {
            Sleep(500);
        }
    }
}
