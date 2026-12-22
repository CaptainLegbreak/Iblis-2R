extern "C" __declspec(dllimport) void* __stdcall ShellExecuteA(void* hWnd, const char* szOperation, const char* szFile, const char* szParameters, const char* szDirectory, int nShowCmd);

bool sub_00000001400879A0(const char* szName, char* szPath);   // 0x00000001400879A0
bool sub_0000000140BC6280(const char* path);   // 0x0000000140BC6280
bool sub_0000000140BC7740(const char* path);   // 0x0000000140BC7740
void sub_00000001400B07D0(const char* szFormat, ...);   // 0x00000001400B07D0

// Resolves the name to a path and opens it with the shell (file or directory), logging the outcome.
// 0x0000000140087C50
void sub_0000000140087C50(const char* szName)
{
    char szPath[0x410] = {};
    if (!sub_00000001400879A0(szName, szPath))
        return;
    if (sub_0000000140BC6280(szPath))
    {
        bool bOpened = (long long)ShellExecuteA(nullptr, "open", szPath, szPath, nullptr, 1) > 32;
        if (bOpened)
            sub_00000001400B07D0("Opening file \"%s\"", szPath);
        else
            sub_00000001400B07D0("Failed to open file \"%s\"", szPath);
    }
    else if (sub_0000000140BC7740(szPath))
    {
        bool bOpened = (long long)ShellExecuteA(nullptr, "open", szPath, szPath, nullptr, 1) > 32;
        if (bOpened)
            sub_00000001400B07D0("Opening directory \"%s\"", szPath);
        else
            sub_00000001400B07D0("Failed to open directory \"%s\"", szPath);
    }
    else
        sub_00000001400B07D0("Could not find \"%s\"", szPath);
}
