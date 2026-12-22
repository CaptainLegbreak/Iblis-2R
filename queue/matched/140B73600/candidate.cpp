#include <string.h>

typedef void* HANDLE;
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned int nFlags, const char* szFrom, int nFromSize, wchar_t* wszTo, int nToSize);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall DeleteFileW(const wchar_t* wszPath);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileW(const wchar_t* wszPath, unsigned int nAccess, unsigned int nShare, void* pSecurity, unsigned int nDisposition, unsigned int nFlags, HANDLE hTemplate);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int nMilliseconds);

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B73600(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B73600(char* szMessage, unsigned long long nSize, unsigned int nError)
{
    if (nError == 0)
        CopyLiteral_140B73600(szMessage, "Success");
    else if (nError == 122)
        CopyLiteral_140B73600(szMessage, "Result too large");
    else if (nError == 87)
        CopyLiteral_140B73600(szMessage, "Invalid argument");
    else if (nError == 1)
        CopyLiteral_140B73600(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, nError);
}

// Makes the lock file afresh; it is deleted when its handle is closed.
inline bool MakeLockFile_140B73600(const wchar_t* wszPath, HANDLE* phFile)
{
    DeleteFileW(wszPath);
    *phFile = CreateFileW(wszPath, 0x80000000, 0, nullptr, 1, 0x04000100, nullptr);
    return *phFile != (HANDLE)-1;
}

// Takes the lock file "<path>.lock", waiting up to five seconds for its present owner.
// 0x0000000140B73600
int sub_0000000140B73600(const char* szPath, HANDLE* phFile)
{
    char szLockPath[0x30C];
    const unsigned long long nLength = strlen(szPath);
    memcpy(szLockPath, szPath, nLength);
    constexpr char szExtension[] = { '.', 'l', 'o', 'c', 'k', 0 };
    memmove(szLockPath + nLength, szExtension, sizeof(szExtension));
    wchar_t wszLockPath[0x30C];
    if (!MultiByteToWideChar(65001, 0, szLockPath, -1, wszLockPath, 0x30C))
    {
        const unsigned int nError = GetLastError();
        char szMessage[0x100];
        ErrorText_140B73600(szMessage, sizeof(szMessage), nError);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to convert path '%s' to wide string. Error (%u): %s", szLockPath, nError, szMessage);
        return 1;
    }
    if (!MakeLockFile_140B73600(wszLockPath, phFile))
    {
        long long nRemaining = 5000000000;   // nanoseconds
        bool bMade;
        do
        {
            if (nRemaining == 0)
            {
                sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to create lock file due to timeout.");
                return 11;
            }
            const long long nStep = nRemaining > 100000000 ? 100000000 : nRemaining;
            Sleep((unsigned int)(nStep / 1000000));
            bMade = MakeLockFile_140B73600(wszLockPath, phFile);
            nRemaining -= nStep;
        } while (!bMade);
    }
    return 0;
}
