// Restores the 32 original bytes saved in the hook (at +0xD9) over the patched code: unprotects the code, copies the
// bytes back, restores the protection and flushes the instruction cache.
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void* lpAddress, unsigned long long dwSize, unsigned long flNewProtect, unsigned long* lpflOldProtect);   // 0x00000001415DC9F8
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();   // 0x00000001415DCA88
extern "C" __declspec(dllimport) int __stdcall FlushInstructionCache(void* hProcess, const void* lpBaseAddress, unsigned long long dwSize);   // 0x00000001415DC868

struct Code_140A19620
{
    unsigned char aBytes[0x20];
};

struct Target_140A19620
{
    char pad00[0x40];
    Code_140A19620* pCode;                  // 0x40
};

struct Hook_140A19620
{
    char pad00[0xD9];
    Code_140A19620 tSaved;                  // 0xD9
};

// 0x0000000140A19620
void sub_0000000140A19620(Hook_140A19620* pHook, Target_140A19620*** pppTarget)
{
    Code_140A19620* pCode = (**pppTarget)->pCode;
    unsigned long nOldProtect;
    if (VirtualProtect(pCode, 0x20, 0x40, &nOldProtect))
    {
        *pCode = pHook->tSaved;
        VirtualProtect(pCode, 0x20, nOldProtect, &nOldProtect);
        FlushInstructionCache(GetCurrentProcess(), pCode, 0x20);
    }
}
