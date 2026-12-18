// DebugMacro.cpp: file-watch callback: on a change event (1) logs the reload and reloads the macro file held at
// +8 (0x1400B17C0).

struct sub_00000001400AEF40_Watcher
{
    void* pUnk00;
    void* pMacroFile;                                  // +0x08
};

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050
void sub_00000001400B17C0(void* pMacroFile);   // 0x00000001400B17C0

// 0x00000001400AEF40
void sub_00000001400AEF40(sub_00000001400AEF40_Watcher* pWatcher, const int* pEvent, const char* const* pszPath)
{
    if (*pEvent == 1)
    {
#line 419 "D2Client\\src\\Debug\\DebugMacro.cpp"
        sub_000000014123B050_Log("Macro", 4, __FILE__, __LINE__, "Reloading file %s...", *pszPath);
        sub_00000001400B17C0(pWatcher->pMacroFile);
    }
}
