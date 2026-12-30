#include "D2R/Allocator.h"

struct SC_HANDLE__;
typedef SC_HANDLE__* SC_HANDLE;
typedef void (__stdcall* LPSERVICE_MAIN_FUNCTIONW)(unsigned long dwNumServicesArgs, wchar_t** lpServiceArgVectors);
struct SERVICE_TABLE_ENTRYW
{
    wchar_t* lpServiceName;
    LPSERVICE_MAIN_FUNCTIONW lpServiceProc;
};
extern "C" __declspec(dllimport) SC_HANDLE __stdcall OpenSCManagerW(const wchar_t* lpMachineName, const wchar_t* lpDatabaseName, unsigned long dwDesiredAccess);
extern "C" __declspec(dllimport) SC_HANDLE __stdcall OpenServiceW(SC_HANDLE hSCManager, const wchar_t* lpServiceName, unsigned long dwDesiredAccess);
extern "C" __declspec(dllimport) int __stdcall CloseServiceHandle(SC_HANDLE hSCObject);
extern "C" __declspec(dllimport) int __stdcall StartServiceCtrlDispatcherW(const SERVICE_TABLE_ENTRYW* lpServiceStartTable);
extern "C" __declspec(dllimport) wchar_t* __stdcall GetCommandLineW();
extern "C" __declspec(dllimport) wchar_t** __stdcall CommandLineToArgvW(const wchar_t* lpCmdLine, int* pNumArgs);
extern "C" __declspec(dllimport) void* __stdcall LocalFree(void* hMem);

extern wchar_t g_0000000141568D18[];   // 0x0000000141568D18
void __stdcall sub_000000014005F550(unsigned long nArgs, wchar_t** ppArgs);   // 0x000000014005F550
int sub_000000014005F1C0(int nArgs, char** ppArgs);   // 0x000000014005F1C0
// iblis: differs its result is returned here

struct Argv_14005F3E0
{
    char** ppArgs;

    Argv_14005F3E0(char** p) : ppArgs(p) {}
    ~Argv_14005F3E0()
    {
        if (ppArgs)
            GetAllocator()->Free(ppArgs);
    }
};
// noalias (non-original): link-time code generation knew that it changes nothing the caller reads
__declspec(noalias) Argv_14005F3E0 sub_000000014005F3E0(int nArgs, wchar_t** ppArgs);   // 0x000000014005F3E0

// Program entry: when the service is installed, hands this process to the service control dispatcher; otherwise
// runs as a program with the command line converted to UTF-8.
// 0x000000014005F610
int sub_000000014005F610(void* hInstance, void* hPrevInstance, char* pCmdLine, int nShowCmd)
{
    SC_HANDLE hManager = OpenSCManagerW(nullptr, nullptr, 0xF003F);
    if (hManager)
    {
        SC_HANDLE hService = OpenServiceW(hManager, g_0000000141568D18, 0xF01FF);
        if (hService)
        {
            CloseServiceHandle(hService);
            CloseServiceHandle(hManager);
            // non-original: the alignment, which gives the table its place on the stack
            alignas(16) SERVICE_TABLE_ENTRYW aTable[2] = { { g_0000000141568D18, sub_000000014005F550 }, { nullptr, nullptr } };
            if (StartServiceCtrlDispatcherW(aTable))
                return 0;
        }
        else
        {
            CloseServiceHandle(hManager);
        }
    }
    wchar_t** ppArgs = CommandLineToArgvW(GetCommandLineW(), &nShowCmd);
    int nResult;
    {
        Argv_14005F3E0 tArgv = sub_000000014005F3E0(nShowCmd, ppArgs);
        if (!tArgv.ppArgs)
            nResult = 1;
        else
            nResult = sub_000000014005F1C0(nShowCmd, tArgv.ppArgs);
    }
    LocalFree(ppArgs);
    return nResult;
}
