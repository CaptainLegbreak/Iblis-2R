#include <string.h>

extern "C" __declspec(dllimport) int __stdcall GetVersionExW(struct _OSVERSIONINFOEXW* pInfo);
extern "C" __declspec(dllimport) int __stdcall GlobalMemoryStatusEx(struct _MEMORYSTATUSEX* pStatus);

struct _OSVERSIONINFOEXW
{
    unsigned long dwOSVersionInfoSize;      // 0x000
    unsigned long dwMajorVersion;           // 0x004
    unsigned long dwMinorVersion;           // 0x008
    unsigned long dwBuildNumber;            // 0x00C
    unsigned long dwPlatformId;             // 0x010
    wchar_t szCSDVersion[128];              // 0x014
    unsigned short wServicePackMajor;       // 0x114
    unsigned short wServicePackMinor;       // 0x116
    unsigned short wSuiteMask;              // 0x118
    unsigned char wProductType;             // 0x11A
    unsigned char wReserved;                // 0x11B
};
struct _MEMORYSTATUSEX
{
    unsigned long dwLength;                 // 0x00
    unsigned long dwMemoryLoad;             // 0x04
    unsigned long long ullTotalPhys;        // 0x08
    unsigned long long ullOther[6];
};

int sub_00000001400D05A0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400D05A0
bool sub_0000000140B3E5F0(unsigned short wMajorVersion, unsigned short wMinorVersion);   // 0x0000000140B3E5F0
// The names of the systems told apart.
extern const char* const g_000000014169AE18[5];   // 0x000000014169AE18
extern char g_0000000141E09440[0x104];   // 0x0000000141E09440
extern unsigned long long g_0000000141E09D80;   // 0x0000000141E09D80

inline bool IsAtLeast(unsigned short nMajor, unsigned short nMinor) { return sub_0000000140B3E5F0(nMajor, nMinor); }
inline unsigned int GetSystemKind()
{
    unsigned int nKind = 0;
    if (IsAtLeast(10, 0))
        nKind = 4;
    else if (IsAtLeast(6, 3))
        nKind = 3;
    else if (IsAtLeast(6, 2))
        nKind = 2;
    else if (IsAtLeast(6, 1))
        nKind = 1;
    return nKind;
}
inline const char* GetSystemName(unsigned int nKind)
{
    const char* szName = g_000000014169AE18[nKind];
    if (!szName)
        szName = g_000000014169AE18[0];
    return szName;
}
inline void CopyString(char* szTo, const char* szFrom, unsigned long long nSize)
{
    const unsigned long long nLength = strlen(szFrom);
    const unsigned long long n = nLength < nSize - 1 ? nLength : nSize - 1;
    memcpy(szTo, szFrom, n);
    szTo[n] = 0;
}
// Leaves the count as it is when the system does not answer.
inline void GetPhysicalMemory(unsigned long long* pBytes)
{
    _MEMORYSTATUSEX tStatus;
    tStatus.dwLength = sizeof(tStatus);
    if (GlobalMemoryStatusEx(&tStatus))
        *pBytes = tStatus.ullTotalPhys;
}

// Records the system's name and version, and how much memory the machine has.
// 0x000000014074F900
void sub_000000014074F900()
{
    const unsigned int nKind = GetSystemKind();
    const char* szName = GetSystemName(nKind);
    if (nKind == 4)
    {
        _OSVERSIONINFOEXW tInfo = {};
        tInfo.dwOSVersionInfoSize = sizeof(tInfo);
        if (GetVersionExW(&tInfo))
            sub_00000001400D05A0(g_0000000141E09440, reinterpret_cast<void*>(sizeof(g_0000000141E09440)), "%s Version %d.%d.%d", szName, tInfo.dwMajorVersion, tInfo.dwMinorVersion, tInfo.dwBuildNumber);
        else
            CopyString(g_0000000141E09440, szName, sizeof(g_0000000141E09440));
    }
    else
        CopyString(g_0000000141E09440, szName, sizeof(g_0000000141E09440));
    unsigned long long nBytes;
    GetPhysicalMemory(&nBytes);
    g_0000000141E09D80 = nBytes;
}
