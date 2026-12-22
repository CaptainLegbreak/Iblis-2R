void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

typedef void (*FileCallback_140D5A9F0)(void** ppFile);

struct sub_0000000140D58220_Hooks
{
    char pad[0x20];
    bool bEnabled;                          // 0x20
    char pad2[0xAF];
    void (*pfnNotify)(sub_0000000140D58220_Hooks* pHooks);   // 0xD0
    char pad3[0x30];
    FileCallback_140D5A9F0 pfnFirst108;        // 0x108
    char pad4[0x28];
    FileCallback_140D5A9F0 pfnSecond138;       // 0x138
};

extern sub_0000000140D58220_Hooks* g_0000000141F64C28;   // 0x0000000141F64C28

// Calls the sound system's file callback at +0x108 (or +0x138 when pSelect is null) with the file. Returns 0 when the wanted
// size was done, 0x16 when not, 0x13 when the system or the callback is missing.
// 0x0000000140D5A9F0
int sub_0000000140D5A9F0(void* pFile, void* pBuffer, unsigned int nWanted, const unsigned int* pDone, void* pSelect)
{
    sub_0000000140D58220_Hooks* pSystem = g_0000000141F64C28;
    if (!pSystem)
    {
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "System not initialized");
        return 0x13;
    }
    FileCallback_140D5A9F0 pfnCallback = pSelect ? pSystem->pfnFirst108 : pSystem->pfnSecond138;
    if (!pfnCallback)
    {
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "Filesystem Callbacks are not all set");
        return 0x13;
    }
    pfnCallback(&pFile);
    return nWanted == *pDone ? 0 : 0x16;
}
