extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct _SYSTEMTIME
{
    unsigned short wYear;                   // 0x00
    unsigned short wMonth;                  // 0x02
    unsigned short wDayOfWeek;              // 0x04
    unsigned short wDay;                    // 0x06
    unsigned short wHour;                   // 0x08
    unsigned short wMinute;                 // 0x0A
    unsigned short wSecond;                 // 0x0C
    unsigned short wMilliseconds;           // 0x0E
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetModuleFileNameW(void* hModule, wchar_t* szFileName, unsigned long nSize);   // 0x000000014154E7E0
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long dwFlags, const wchar_t* szWide,
    int nWide, char* szMulti, int nMulti, const char* szDefault, int* pUsedDefault);   // 0x000000014154EA90
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned long dwFlags, const char* szMulti,
    int nMulti, wchar_t* szWide, int nWide);   // 0x000000014154EA70
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryW(const wchar_t* szPath, void* pSecurity);   // 0x000000014154EA28
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();                                  // 0x000000014154EA58
extern "C" __declspec(dllimport) unsigned long __stdcall GetFileAttributesW(const wchar_t* szPath);       // 0x000000014154E6C0
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();                           // 0x000000014154EA30

char* sub_00000001414E10A4(const char* sz, int ch);                                      // 0x00000001414E10A4
unsigned long long sub_00000001414F1B28(const char* sz, unsigned long long nMax);        // 0x00000001414F1B28
int sub_00000001400D0630(char* szBuffer, const char* szFormat, ...);                     // 0x00000001400D0630

extern char g_0000000141E3F590[260];   // 0x0000000141E3F590

static __forceinline void SStrCopySafe(char* szDest, const char* szSource, unsigned long long nSize)
{
    if (nSize == 0)
    {
        return;
    }
    const unsigned long long nSourceLength = strlen(szSource);
    const unsigned long long nLength = nSourceLength < nSize - 1 ? nSourceLength : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

static __forceinline unsigned long long SStrCatSafe(char* szDest, const char* szSource, unsigned long long nSize)
{
    const unsigned long long nDestLength = sub_00000001414F1B28(szDest, nSize);
    if (nDestLength == nSize)
    {
        return nDestLength;
    }
    const unsigned long long nSourceLength = strlen(szSource);
    const unsigned long long nLength = nSourceLength + nDestLength < nSize - 1 ? nSourceLength + nDestLength : nSize - 1;
    memcpy(szDest + nDestLength, szSource, nLength - nDestLength);
    szDest[nLength] = 0;
    return nSourceLength + nDestLength;
}

static __forceinline int MakeDirectory(const wchar_t* szPath)
{
    if (CreateDirectoryW(szPath, nullptr))
    {
        return 1;
    }
    const unsigned long nError = GetLastError();
    if (nError != 183 && nError != 5)
    {
        return 0;
    }
    const unsigned long nAttributes = GetFileAttributesW(szPath);
    if (nAttributes == 0xFFFFFFFF)
    {
        return 0;
    }
    return nAttributes & 0x10 ? 1 : 0;
}

// Makes the path of a new error log. It goes into the folder that was set for logs, or else into Errors next to the program.
// 0x0000000140B57CC0
void sub_0000000140B57CC0(const char* szSuffix, const char* szExtension, char* szLogPath, int nLogPathSize, const _SYSTEMTIME* pTime)
{
    nLogPathSize = 260;
    if (!szSuffix)
    {
        szSuffix = " Log";
    }
    wchar_t wszExePath[260];
    GetModuleFileNameW(nullptr, wszExePath, 260);
    char szExePath[260];
    WideCharToMultiByte(65001, 0, wszExePath, -1, szExePath, 260, nullptr, nullptr);
    wchar_t wszLogPath[260];
    if (g_0000000141E3F590[0])
    {
        char* pSlash = sub_00000001414E10A4(g_0000000141E3F590, '\\');
        const unsigned long long nPathLength = strlen(g_0000000141E3F590);
        if (pSlash != &g_0000000141E3F590[nPathLength - 1])
        {
            SStrCopySafe(g_0000000141E3F590 + nPathLength, "\\", 260 - nPathLength);
        }
        MultiByteToWideChar(65001, 0, g_0000000141E3F590, -1, wszLogPath, 260);
        if (MakeDirectory(wszLogPath))
        {
            SStrCopySafe(szLogPath, g_0000000141E3F590, (unsigned int)nLogPathSize);
        }
        else
        {
            SStrCopySafe(szLogPath, szExePath, (unsigned int)nLogPathSize);
            pSlash = sub_00000001414E10A4(szLogPath, '\\');
            if (pSlash)
            {
                pSlash[1] = 0;
            }
            else
            {
                szLogPath[0] = 0;
            }
        }
    }
    else
    {
        SStrCopySafe(szLogPath, szExePath, (unsigned int)nLogPathSize);
        char* pSlash = sub_00000001414E10A4(szLogPath, '\\');
        if (pSlash)
        {
            pSlash[1] = 0;
        }
        else
        {
            pSlash = szLogPath + strlen(szLogPath);
        }
        SStrCatSafe(szLogPath, "Errors\\", (unsigned int)nLogPathSize);
        MultiByteToWideChar(65001, 0, szLogPath, -1, wszLogPath, 260);
        if (!MakeDirectory(wszLogPath))
        {
            pSlash[1] = 0;
        }
    }

    char szFileName[260];
    sub_00000001400D0630(szFileName, "%04d-%02d-%02d %02d.%02d.%02d %s - %d.%s", pTime->wYear, pTime->wMonth, pTime->wDay, pTime->wHour,
        pTime->wMinute, pTime->wSecond, szSuffix, GetCurrentProcessId(), szExtension);
    SStrCatSafe(szLogPath, szFileName, (unsigned int)nLogPathSize);
}
