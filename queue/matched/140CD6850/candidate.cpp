void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

typedef bool (*FileCallback_140CD6850)(void** ppFile);

struct sub_0000000140CD3FC0_Hooks
{
    char pad[0x20];
    bool bEnabled;                          // 0x20
    char pad2[0xAF];
    void (*pfnNotify)(sub_0000000140CD3FC0_Hooks* pHooks);   // 0xD0
    char pad3[0x38];
    FileCallback_140CD6850 pfnFirst;        // 0x110
    char pad4[0x28];
    FileCallback_140CD6850 pfnSecond;       // 0x140
};

extern sub_0000000140CD3FC0_Hooks* g_0000000141E759B8;   // 0x0000000141E759B8

// Calls the sound system's file callback at +0x110 (or +0x140 when pSelect is null) with the file. Returns 0 on
// success, 0x14 when the callback fails, 0x13 when the system or the callback is missing.
// 0x0000000140CD6850
int sub_0000000140CD6850(void* pFile, void* pUnused, void* pSelect)
{
    sub_0000000140CD3FC0_Hooks* pSystem = g_0000000141E759B8;
    if (!pSystem)
    {
        sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "System not initialized");
        return 0x13;
    }
    FileCallback_140CD6850 pfnCallback = pSelect ? pSystem->pfnFirst : pSystem->pfnSecond;
    if (!pfnCallback)
    {
        sub_0000000140B57020("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "Filesystem Callbacks are not all set");
        return 0x13;
    }
    return pfnCallback(&pFile) ? 0 : 0x14;
}
