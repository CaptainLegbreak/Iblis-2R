#include <string.h>

struct Guid_140B586A0
{
    unsigned int nData1;
    unsigned short nData2;
    unsigned short nData3;
    unsigned char aData4[8];
};
extern const Guid_140B586A0 g_00000001415E3220;   // 0x00000001415E3220
extern "C" __declspec(dllimport) long __stdcall SHGetKnownFolderPath(const Guid_140B586A0* pFolder, unsigned int nFlags, void* hToken, wchar_t** pwszPath);
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* pMemory);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned int nFlags, const wchar_t* wszFrom, int nFromSize, char* szTo, int nToSize, const char* szDefault, int* pUsedDefault);

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B586A0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B586A0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B586A0(char* szMessage, unsigned long long nSize, const SystemError_140B586A0& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B586A0(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B586A0(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B586A0(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B586A0(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

// Appends szSource to the string in szDest, a buffer of nSize bytes, always terminating it; returns the length the
// result would have had with room enough (strlcat).
// 0x0000000140BC5F20
static __declspec(noinline) unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    char* pEnd = szDest + nDestLength;
    struct { unsigned long long v; } nSourceLengthHeld;   // non-original: a one-member struct decides the register
    nSourceLengthHeld.v = strlen(szSource);
    if (nRoom)
    {
        unsigned long long nCopy = nSourceLengthHeld.v < nRoom - 1 ? nSourceLengthHeld.v : nRoom - 1;
        memcpy(pEnd, szSource, nCopy);
        pEnd[nCopy] = 0;
    }
    return nSourceLengthHeld.v + nDestLength;
}

void sub_0000000140BC6CC0(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140BC6CC0
// iblis: differs the size is a size_t

__forceinline unsigned long long StrCopy_140B586A0(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    if (nSize)
    {
        unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}

__forceinline unsigned long long StrCat_140B586A0(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    return nDestLength + StrCopy_140B586A0(szDest + nDestLength, nRoom, szSource);
}

inline bool IsSlash_140B586A0(char c) { return c == '/' || c == '\\'; }

// Joins a relative path to a base path in the caller's buffer (an absolute one replaces it) and normalizes the result.
inline void JoinPath_140B586A0(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath)
{
    if (szBase && szBase != szOut)
        StrCopy_140B586A0(szOut, nSize, szBase);
    char* pEnd = szOut + strlen(szOut);
    if (pEnd > szOut)
    {
        if (pEnd[-1] == '\\')
            pEnd[-1] = '/';
        else if (pEnd[-1] != '/')
            StrCat_140B586A0(szOut, nSize, "/");
    }
    if (szPath && *szPath)
    {
        if (IsSlash_140B586A0(szPath[0]) || (szPath[1] == ':' && IsSlash_140B586A0(szPath[2])))
            *szOut = 0;
        sub_0000000140BC5F20(szOut, nSize, szPath);
    }
    sub_0000000140BC6CC0(szOut, nSize, szOut);
}

// Writes the path of the game's folder in the user's application data into a buffer of 780 bytes.
// 0x0000000140B586A0
unsigned char sub_0000000140B586A0(char* szOut)
{
    wchar_t* wszAppData;
    if (SHGetKnownFolderPath(&g_00000001415E3220, 0, nullptr, &wszAppData) < 0)
    {
        const SystemError_140B586A0 tError = { GetLastError() };
        char szMessage[0x100];
        ErrorText_140B586A0(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read %%AppData%% path. Error (%u): %s", tError.nCode, szMessage);
        return 1;
    }
    char szAppData[0x30C];
    const int nLength = WideCharToMultiByte(65001, 0, wszAppData, -1, szAppData, sizeof(szAppData), nullptr, nullptr);
    CoTaskMemFree(wszAppData);
    if (nLength == 0)
        return 1;
    if (nLength >= (int)sizeof(szAppData))
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Path to %%AppData%% is too long. It exceeds %d characters.", (int)sizeof(szAppData));
        return 1;
    }
    constexpr char szFolder[] = { 'B', 'a', 't', 't', 'l', 'e', '.', 'n', 'e', 't', '/', 'A', 'r', 'm', 'a', 'd', 'i', 'l', 'l', 'o', 0 };
    if (nLength + 1 + (unsigned int)sizeof(szFolder) > 0x30C)
        return 4;
    JoinPath_140B586A0(szOut, 0x30C, szAppData, szFolder);
    return 0;
}
