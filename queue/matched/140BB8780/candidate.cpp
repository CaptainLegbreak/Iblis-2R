// 0x0000000140BB8780  true when Windows is at least the given major.minor version (VersionHelpers'
// IsWindowsVersionOrGreater with service pack 0).

typedef unsigned short WORD;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef int BOOL;
typedef unsigned long long DWORDLONG;

struct _OSVERSIONINFOEXW
{
    DWORD dwOSVersionInfoSize;
    DWORD dwMajorVersion;
    DWORD dwMinorVersion;
    DWORD dwBuildNumber;
    DWORD dwPlatformId;
    wchar_t szCSDVersion[128];
    WORD wServicePackMajor;
    WORD wServicePackMinor;
    WORD wSuiteMask;
    BYTE wProductType;
    BYTE wReserved;
};

extern "C" __declspec(dllimport) DWORDLONG __stdcall VerSetConditionMask(DWORDLONG ConditionMask, DWORD TypeMask, BYTE Condition);
extern "C" __declspec(dllimport) BOOL __stdcall VerifyVersionInfoW(_OSVERSIONINFOEXW* lpVersionInformation, DWORD dwTypeMask, DWORDLONG dwlConditionMask);

static inline bool IsWindowsVersionOrGreater_140BB8780(WORD wMajorVersion, WORD wMinorVersion, WORD wServicePackMajor)
{
    _OSVERSIONINFOEXW osvi = { sizeof(osvi), 0, 0, 0, 0, {0}, 0, 0 };
    DWORDLONG const dwlConditionMask = VerSetConditionMask(
        VerSetConditionMask(
            VerSetConditionMask(0, 0x2, 3),
            0x1, 3),
        0x20, 3);
    osvi.dwMajorVersion = wMajorVersion;
    osvi.dwMinorVersion = wMinorVersion;
    osvi.wServicePackMajor = wServicePackMajor;
    return VerifyVersionInfoW(&osvi, 0x2 | 0x1 | 0x20, dwlConditionMask) != 0;
}

// 0x0000000140BB8780
bool sub_0000000140BB8780(WORD wMajorVersion, WORD wMinorVersion)
{
    return IsWindowsVersionOrGreater_140BB8780(wMajorVersion, wMinorVersion, 0);
}
