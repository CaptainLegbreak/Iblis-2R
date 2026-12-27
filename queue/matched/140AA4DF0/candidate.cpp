// iblis: std:c++17
// iblis: eh:sc
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock) noexcept(false);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned long dwFlags, const char* szText, int nText, wchar_t* pBuffer, int nBuffer);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long dwFlags, const wchar_t* szText, int nText, char* pBuffer, int nBuffer, const char* szDefault, int* pbDefault) noexcept(false);
extern "C" __declspec(dllimport) unsigned long __stdcall GetFullPathNameW(const wchar_t* szFile, unsigned long nBuffer, wchar_t* pBuffer, wchar_t** ppFilePart);

struct FileSystem_140AA5090;
FileSystem_140AA5090* sub_0000000140AA5090();   // 0x0000000140AA5090
// iblis: differs the file system object, whose locks are reached at byte offsets

struct Paths_140AA4DF0
{
    char unk0x00[0x24];
    char szBase[0x104];             // 0x24
};
extern Paths_140AA4DF0 g_0000000141C43E70;   // 0x0000000141C43E70
// iblis: differs the characters are the base folder kept inside this structure

void sub_0000000140AA4640(char* szPath);   // 0x0000000140AA4640
int sub_0000000140AA8420(char* szBuffer, const char* szFormat, ...);   // 0x0000000140AA8420

// Holds the lock on the file system's paths and gives access to them.
struct Guard_140AA4DF0
{
    Paths_140AA4DF0* pPaths;

    Guard_140AA4DF0() noexcept
    {
        AcquireSRWLockExclusive((char*)sub_0000000140AA5090() + 0x1400);
        pPaths = &g_0000000141C43E70;
    }
    // 0x0000000140AA2180
    ~Guard_140AA4DF0() { ReleaseSRWLockExclusive((char*)sub_0000000140AA5090() + 0x1400); }
};

// The base folder, found on first use.
inline const char* GetBase(Paths_140AA4DF0* pPaths)
{
    if (!pPaths->szBase[0])
        sub_0000000140AA4640(pPaths->szBase);
    return pPaths->szBase;
}

// The part of a path after its last slash.
inline const char* GetFileName(const char* szPath)
{
    const char* p = szPath;
    for (int c = *p++; c; c = *p++)
    {
        if (c == '/' || c == '\\')
            szPath = p;
    }
    return szPath;
}

inline void GetFullPath(const char* szPath, char* szResult, unsigned long long nResult)
{
    wchar_t aPath[0x104];
    wchar_t aFull[0x104];
    if (!MultiByteToWideChar(65001, 0, szPath, -1, aPath, 0x104))
        return;
    const unsigned long nLength = GetFullPathNameW(aPath, 0x104, aFull, nullptr);
    if (nLength > 0 && nLength < 0x104)
        WideCharToMultiByte(65001, 0, aFull, -1, szResult, (int)nResult, nullptr, nullptr);
}

// The full path of a file in the base folder. Folders in the given name are dropped when asked for.
// 0x0000000140AA4DF0
void sub_0000000140AA4DF0(const char* szName, char* szResult, unsigned long long nResult, int bNameOnly)
{
    Guard_140AA4DF0 tGuard;
    const char* szBase = GetBase(tGuard.pPaths);
    if (bNameOnly)
        szName = GetFileName(szName);
    char szPath[0x104];
    sub_0000000140AA8420(szPath, "%s%s", szBase, szName);
    GetFullPath(szPath, szResult, nResult);
}
