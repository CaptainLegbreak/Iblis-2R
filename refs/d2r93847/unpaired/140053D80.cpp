// Resolves K32GetModuleInformation from kernel32.dll into 0x1435B3AD8. Written from the disassembly.

extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* szModuleName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* szProcName);
extern void* g_00000001435B3AD8;   // 0x00000001435B3AD8

// 0x0000000140053D80
void sub_0000000140053D80()
{
    g_00000001435B3AD8 = GetProcAddress(GetModuleHandleA("kernel32.dll"), "K32GetModuleInformation");
}
