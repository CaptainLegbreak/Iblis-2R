// Resolves NtQueryInformationThread from ntdll.dll into 0x1435B3AC8. Written from the disassembly.

extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* szModuleName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* szProcName);
extern void* g_00000001435B3AC8;   // 0x00000001435B3AC8

// 0x0000000140053CF0
void sub_0000000140053CF0()
{
    g_00000001435B3AC8 = GetProcAddress(GetModuleHandleA("ntdll.dll"), "NtQueryInformationThread");
}
