// The game's file hooks for FMOD: two sets (archive and loose files), each with ready, open and size callbacks.
struct FileHooks_140D5A780
{
    bool (*pfnOpen)(void** ppHandle, const char* szName, const char* szMode);   // +0x00
    char pad08[0x20 - 0x08];
    bool (*pfnIsReady)();                                                      // +0x20
    bool (*pfnGetSize)(void** ppHandle, unsigned int* pSize);                 // +0x28
};

struct sub_0000000140D58220_Hooks
{
    char pad[0x20];
    bool bEnabled;                          // 0x20
    char pad2[0xAF];
    void (*pfnNotify)(sub_0000000140D58220_Hooks* pHooks);   // 0xD0
    char pad3[0xF8 - 0xD8];
    FileHooks_140D5A780 tArchive;           // 0xF8
    FileHooks_140D5A780 tLoose;             // 0x128
};
extern sub_0000000140D58220_Hooks* g_0000000141F64C28;   // 0x0000000141F64C28

void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// FMOD's file-open callback: opens the file through the game's hooks (the archive set when the user data says so)
// and reports its size. Returns FMOD_OK, FMOD_ERR_FILE_NOTFOUND (0x13) or FMOD_ERR_FILE_BAD (0x17).
// 0x0000000140D5A780
int sub_0000000140D5A780(const char* szName, int nUnicode, unsigned int* pFileSize, void** ppHandle, void** ppUserData)
{
    sub_0000000140D58220_Hooks* pHooks = g_0000000141F64C28;
    if (!pHooks)
    {
        sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "System not initialized");
        return 0x17;
    }
    bool (*pfnIsReady)();
    bool (*pfnGetSize)(void**, unsigned int*);
    bool (*pfnOpen)(void**, const char*, const char*);
    if (*ppUserData)
    {
        pfnIsReady = pHooks->tArchive.pfnIsReady;
        pfnGetSize = pHooks->tArchive.pfnGetSize;
        pfnOpen = pHooks->tArchive.pfnOpen;
    }
    else
    {
        pfnIsReady = pHooks->tLoose.pfnIsReady;
        pfnGetSize = pHooks->tLoose.pfnGetSize;
        pfnOpen = pHooks->tLoose.pfnOpen;
    }
    const char* szError;
    if (!pfnIsReady || !pfnGetSize || !pfnOpen)
    {
        szError = "Filesystem Callbacks are not all set";
    }
    else
    {
        if (!pfnIsReady())
            return 0x17;
        if (!pfnOpen(ppHandle, szName, "r"))
        {
            szError = "File open callback failed";
        }
        else
        {
            unsigned int nSize = 0;
            if (!pfnGetSize(ppHandle, &nSize))
            {
                sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", "File size callback failed");
                return 0x13;
            }
            if (pFileSize)
                *pFileSize = nSize;
            return 0;
        }
    }
    sub_0000000140BD1C10("SoundEngine", 4, "<>", 0, "%s %s", "INTERNAL", szError);
    return 0x17;
}
