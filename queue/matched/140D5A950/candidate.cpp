void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

typedef bool (*FileCallback_140D5A950)(void** ppFile);

struct sub_0000000140D58220_Hooks
{
    char pad[0x20];
    bool bEnabled;                          // 0x20
    char pad2[0xAF];
    void (*pfnNotify)(sub_0000000140D58220_Hooks* pHooks);   // 0xD0
    char pad3[0x28];
    FileCallback_140D5A950 pfnFirst100;        // 0x100
    char pad4[0x28];
    FileCallback_140D5A950 pfnSecond130;       // 0x130
};

extern sub_0000000140D58220_Hooks* g_0000000141F64C28;   // 0x0000000141F64C28

// Calls the sound system's file callback at +0x100 (or +0x130 when pSelect is null) with the file. Returns 0 on
// success, 0x13 when the callback fails, 0x13 when the system or the callback is missing.
// 0x0000000140D5A950
int sub_0000000140D5A950(void* pFile, void* pSelect)
{
    sub_0000000140D58220_Hooks* pSystem = g_0000000141F64C28;
    if (!pSystem)
    {
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "System not initialized");
        return 0x13;
    }
    FileCallback_140D5A950 pfnCallback = pSelect ? pSystem->pfnFirst100 : pSystem->pfnSecond130;
    if (!pfnCallback)
    {
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "Filesystem Callbacks are not all set");
        return 0x13;
    }
    return pfnCallback(&pFile) ? 0 : 0x13;
}
