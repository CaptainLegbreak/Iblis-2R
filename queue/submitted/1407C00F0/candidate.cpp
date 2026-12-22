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

int sub_00000001400E7CB0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400E7CB0
bool sub_0000000140BB8780(unsigned short wMajorVersion, unsigned short wMinorVersion);   // 0x0000000140BB8780
// The names of the systems told apart.
extern const char* const g_00000001417880B8[5];   // 0x00000001417880B8
extern char g_0000000141EF86C0[0x104];   // 0x0000000141EF86C0
extern unsigned long long g_0000000141EF8FF0;   // 0x0000000141EF8FF0

inline bool IsAtLeast(unsigned short nMajor, unsigned short nMinor) { return sub_0000000140BB8780(nMajor, nMinor); }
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
    const char* szName = g_00000001417880B8[nKind];
    if (!szName)
        szName = g_00000001417880B8[0];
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
// 0x00000001407C00F0
void sub_00000001407C00F0()
{
    const unsigned int nKind = GetSystemKind();
    const char* szName = GetSystemName(nKind);
    if (nKind == 4)
    {
        _OSVERSIONINFOEXW tInfo = {};
        tInfo.dwOSVersionInfoSize = sizeof(tInfo);
        if (GetVersionExW(&tInfo))
            sub_00000001400E7CB0(g_0000000141EF86C0, reinterpret_cast<void*>(sizeof(g_0000000141EF86C0)), "%s Version %d.%d.%d", szName, tInfo.dwMajorVersion, tInfo.dwMinorVersion, tInfo.dwBuildNumber);
        else
            CopyString(g_0000000141EF86C0, szName, sizeof(g_0000000141EF86C0));
    }
    else
        CopyString(g_0000000141EF86C0, szName, sizeof(g_0000000141EF86C0));
    unsigned long long nBytes;
    GetPhysicalMemory(&nBytes);
    g_0000000141EF8FF0 = nBytes;
}
