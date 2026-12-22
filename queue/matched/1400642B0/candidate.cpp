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
extern _SERVICE_STATUS g_00000001419D40C8;   // 0x00000001419D40C8
extern SERVICE_STATUS_HANDLE__* g_0000000141EBE5A0;   // 0x0000000141EBE5A0
void sub_0000000140064110(unsigned long dwControl);   // 0x0000000140064110
struct Argv_140064140
{
    char** ppArgs;

    Argv_140064140(char** p) : ppArgs(p) {}
    ~Argv_140064140()
    {
        if (ppArgs)
            GetAllocator()->Free(ppArgs);
    }
};
// noalias: the link had this function's body and knew that it changes nothing the caller reads
__declspec(noalias) Argv_140064140 sub_0000000140064140(int nArgs, wchar_t** ppArgs);   // 0x0000000140064140
void sub_0000000140063EC0(int nArgs, char** ppArgs);   // 0x0000000140063EC0
// 0x00000001400642B0
void sub_00000001400642B0(unsigned long nArgs, wchar_t** ppArgs)
{
    Argv_140064140 tArgs = sub_0000000140064140(nArgs, ppArgs);
    if (!tArgs.ppArgs)
        return;
    g_0000000141EBE5A0 = RegisterServiceCtrlHandlerW(L"DIABLO2SRV", sub_0000000140064110);
    SetServiceStatus(g_0000000141EBE5A0, &g_00000001419D40C8);
    sub_0000000140063EC0(nArgs, tArgs.ppArgs);
    g_00000001419D40C8.dwCurrentState = 1;   // SERVICE_STOPPED
    SetServiceStatus(g_0000000141EBE5A0, &g_00000001419D40C8);
    GetAllocator()->Free(tArgs.ppArgs);
    tArgs.ppArgs = nullptr;
}
