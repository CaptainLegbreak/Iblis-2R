extern "C" __declspec(dllimport) void* __stdcall ShellExecuteA(void* hWnd, const char* szOperation, const char* szFile, const char* szParameters, const char* szDirectory, int nShowCmd);

bool sub_0000000140078B50(const char* szName, char* szPath);   // 0x0000000140078B50
bool sub_0000000140B4BEE0(const char* path);   // 0x0000000140B4BEE0
bool sub_0000000140B4D3A0(const char* path);   // 0x0000000140B4D3A0
void sub_000000014009F9C0(const char* szFormat, ...);   // 0x000000014009F9C0

// Resolves the name to a path and opens it with the shell (file or directory), logging the outcome.
// 0x0000000140078E00
void sub_0000000140078E00(const char* szName)
{
    char szPath[0x410] = {};
    if (!sub_0000000140078B50(szName, szPath))
        return;
    if (sub_0000000140B4BEE0(szPath))
    {
        bool bOpened = (long long)ShellExecuteA(nullptr, "open", szPath, szPath, nullptr, 1) > 32;
        if (bOpened)
            sub_000000014009F9C0("Opening file \"%s\"", szPath);
        else
            sub_000000014009F9C0("Failed to open file \"%s\"", szPath);
    }
    else if (sub_0000000140B4D3A0(szPath))
    {
        bool bOpened = (long long)ShellExecuteA(nullptr, "open", szPath, szPath, nullptr, 1) > 32;
        if (bOpened)
            sub_000000014009F9C0("Opening directory \"%s\"", szPath);
        else
            sub_000000014009F9C0("Failed to open directory \"%s\"", szPath);
    }
    else
        sub_000000014009F9C0("Could not find \"%s\"", szPath);
}
