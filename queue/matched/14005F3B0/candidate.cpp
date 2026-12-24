// The service control handler that 0x14005F550 registers (the slot 0x14154E0A8 call there takes this function, and
// its result is the status handle passed with the service status here): stop and shutdown report STOP_PENDING,
// interrogate reports the status unchanged. The slot 0x14154E0B0 is SetServiceStatus.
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

extern _SERVICE_STATUS g_00000001418E50E8;   // 0x00000001418E50E8
extern SERVICE_STATUS_HANDLE__* g_0000000141DCF2C8;   // 0x0000000141DCF2C8

// 0x000000014005F3B0
void sub_000000014005F3B0(unsigned long dwControl)
{
	switch (dwControl)
	{
	case 1:   // SERVICE_CONTROL_STOP
	case 5:   // SERVICE_CONTROL_SHUTDOWN
		g_00000001418E50E8.dwCurrentState = 3;   // SERVICE_STOP_PENDING
		SetServiceStatus(g_0000000141DCF2C8, &g_00000001418E50E8);
		break;
	case 4:   // SERVICE_CONTROL_INTERROGATE
		SetServiceStatus(g_0000000141DCF2C8, &g_00000001418E50E8);
		break;
	}
}
