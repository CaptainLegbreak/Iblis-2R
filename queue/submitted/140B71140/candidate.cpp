#include <string.h>

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int nCodePage, unsigned int nFlags, const char* szFrom, int nFromSize, wchar_t* wszTo, int nToSize);
extern "C" __declspec(dllimport) unsigned int __stdcall GetFullPathNameW(const wchar_t* wszPath, unsigned int nSize, wchar_t* wszOut, wchar_t** ppFileName);
extern "C" __declspec(dllimport) int __stdcall GetVolumePathNameW(const wchar_t* wszPath, wchar_t* wszOut, unsigned int nSize);
extern "C" __declspec(dllimport) unsigned int __stdcall GetDriveTypeW(const wchar_t* wszRoot);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B71140
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B71140(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B71140(char* szMessage, unsigned long long nSize, const SystemError_140B71140& tError)
{
    if (tError.nCode == 0)
        CopyLiteral_140B71140(szMessage, "Success");
    else if (tError.nCode == 122)
        CopyLiteral_140B71140(szMessage, "Result too large");
    else if (tError.nCode == 87)
        CopyLiteral_140B71140(szMessage, "Invalid argument");
    else if (tError.nCode == 1)
        CopyLiteral_140B71140(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

// What kind of drive a path is on: 0 unknown, 1 network, 2 fixed, 3 removable, 4 a RAM disk.
// 0x0000000140B71140
int sub_0000000140B71140(const char* szPath)
{
    wchar_t wszPath[0x30C] = {};
    if (!MultiByteToWideChar(65001, 0, szPath, -1, wszPath, 0x30C))
        return 0;
    wchar_t wszFullPath[0x30C];
    const unsigned int nLength = GetFullPathNameW(wszPath, 0x30C, wszFullPath, nullptr);
    if (nLength == 0 || nLength >= 0x30C)
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to get full path name for path '%s'.", szPath);
        return 0;
    }
    wchar_t wszVolume[0x30C];
    if (!GetVolumePathNameW(wszFullPath, wszVolume, 0x30C))
    {
        const SystemError_140B71140 tError = { GetLastError() };
        char szMessage[0x100];
        ErrorText_140B71140(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to get volume name for path '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
        return 0;
    }
    switch (GetDriveTypeW(wszVolume))
    {
    case 4:
        return 1;
    case 3:
        return 2;
    case 2:
    case 5:
        return 3;
    case 6:
        return 4;
    case 0:
    case 1:
        return 0;
    default:
        return 0;
    }
}
