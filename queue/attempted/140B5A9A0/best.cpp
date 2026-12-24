// The import slot at 0x14154EA68 is kernel32's VirtualProtectEx: it takes the current process handle, an address,
// a 64-bit size, a 32-bit protection and a pointer to a 32-bit old protection, and returns a BOOL.
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();
extern "C" __declspec(dllimport) int __stdcall VirtualProtectEx(void* hProcess, void* lpAddress, unsigned long long dwSize, unsigned long flNewProtect, unsigned long* lpflOldProtect);

// Changes the protection of a range in this process and reports the old protection on success.
// 0x0000000140B5A9A0
int sub_0000000140B5A9A0(void* pUnused, void* pAddress, unsigned long long nSize, unsigned long nNewProtect, unsigned long* pOldProtect)
{
    unsigned long nOldProtect;
    if (!VirtualProtectEx(GetCurrentProcess(), pAddress, nSize, nNewProtect, &nOldProtect))
        return 0;
    *pOldProtect = nOldProtect;
    return 1;
}
