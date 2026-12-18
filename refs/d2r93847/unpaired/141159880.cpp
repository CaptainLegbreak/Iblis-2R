// The module that contains the address 0x141E78D40 (GetModuleHandleExW, FROM_ADDRESS | UNCHANGED_REFCOUNT).
// Written from the disassembly.

extern "C" __declspec(dllimport) int __stdcall GetModuleHandleExW(unsigned long dwFlags, const wchar_t* szModuleName, void** phModule);
extern const unsigned char g_0000000141E78D40[];   // 0x0000000141E78D40

// 0x0000000141159880
void* sub_0000000141159880()
{
    void* hModule = nullptr;
    GetModuleHandleExW(6, reinterpret_cast<const wchar_t*>(g_0000000141E78D40), &hModule);
    return hModule;
}
