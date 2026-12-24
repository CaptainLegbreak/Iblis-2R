#include "D2R/Allocator.h"
// The service's main entry: converts the arguments to UTF-8, registers the control handler, reports running, runs
// the service, then reports stopped.
struct _SERVICE_STATUS
{
	unsigned long dwServiceType;              // +0x00
	unsigned long dwCurrentState;             // +0x04
	unsigned long dwControlsAccepted;         // +0x08
	unsigned long dwWin32ExitCode;            // +0x0C
	unsigned long dwServiceSpecificExitCode;  // +0x10
	unsigned long dwCheckPoint;               // +0x14
	unsigned long dwWaitHint;                 // +0x18
};
struct SERVICE_STATUS_HANDLE__ { int unused; };
extern "C" __declspec(dllimport) int __stdcall SetServiceStatus(SERVICE_STATUS_HANDLE__* hServiceStatus, _SERVICE_STATUS* lpServiceStatus);
extern "C" __declspec(dllimport) SERVICE_STATUS_HANDLE__* __stdcall RegisterServiceCtrlHandlerW(const wchar_t* lpServiceName, void (__stdcall* lpHandlerProc)(unsigned long));
extern _SERVICE_STATUS g_00000001418E50E8;   // 0x00000001418E50E8
extern SERVICE_STATUS_HANDLE__* g_0000000141DCF2C8;   // 0x0000000141DCF2C8
void sub_000000014005F3B0(unsigned long dwControl);   // 0x000000014005F3B0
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
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) Argv_14005F3E0 sub_000000014005F3E0(int nArgs, wchar_t** ppArgs);   // 0x000000014005F3E0
void sub_000000014005F1C0(int nArgs, char** ppArgs);   // 0x000000014005F1C0
// 0x000000014005F550
void sub_000000014005F550(unsigned long nArgs, wchar_t** ppArgs)
{
    Argv_14005F3E0 tArgs = sub_000000014005F3E0(nArgs, ppArgs);
    if (!tArgs.ppArgs)
        return;
    g_0000000141DCF2C8 = RegisterServiceCtrlHandlerW(L"DIABLO2SRV", sub_000000014005F3B0);
    SetServiceStatus(g_0000000141DCF2C8, &g_00000001418E50E8);
    sub_000000014005F1C0(nArgs, tArgs.ppArgs);
    g_00000001418E50E8.dwCurrentState = 1;   // SERVICE_STOPPED
    SetServiceStatus(g_0000000141DCF2C8, &g_00000001418E50E8);
    GetAllocator()->Free(tArgs.ppArgs);
    tArgs.ppArgs = nullptr;
}
