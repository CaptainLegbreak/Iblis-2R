// 0x0000000140B6DC00  runs the worker's transfer; a fault goes to the filter, which decides whether to wait half a second and retry
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Worker_140B6DC00;
void sub_0000000140B73E70(int nAttempts, void* pTask);   // 0x0000000140B73E70
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140B6E360(Worker_140B6DC00* pWorker, void* pBuffer, unsigned long long nSize, unsigned long long* pDone, void* pReserved);   // 0x0000000140B6E360
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140B73EB0(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140B73EB0
struct Worker_140B6DC00
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50
    char pad54[0x14];
    int* pState;                            // 0x68

    int sub_0000000140B6DC00(void* pBuffer, unsigned long long nSize);   // 0x0000000140B6DC00
};


// 0x0000000140B6DC00
int Worker_140B6DC00::sub_0000000140B6DC00(void* pBuffer, unsigned long long nSize)
{
    int nAttempts = 0;
    int nResult;
    unsigned long long aDone[2];
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            nResult = sub_0000000140B6E360(this, pBuffer, nSize, aDone, 0);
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
