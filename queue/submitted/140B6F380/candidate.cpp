extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Worker_140B6F380
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50
};

void sub_0000000140B6F3D0(Worker_140B6F380* pWorker);   // 0x0000000140B6F3D0
void sub_0000000140B73E70(int nAttempts, void* pTask);   // 0x0000000140B73E70
int sub_0000000140B73EB0(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140B73EB0

// Runs the worker; a fault is reported to the filter, which decides whether to wait half a second and run it again.
// 0x0000000140B6F380
void sub_0000000140B6F380(Worker_140B6F380* pWorker)
{
    int nAttempts = 0;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            sub_0000000140B6F3D0(pWorker);
            sub_0000000140B73E70(nAttempts, pWorker->pTask);
            return;
        }
        __except (pInfo = (_EXCEPTION_POINTERS*)_exception_info(),
                  sub_0000000140B73EB0(pInfo, pWorker->pOwner, pWorker->nKind, ++nAttempts, pWorker->pTask))
        {
            Sleep(500);
        }
    }
}
