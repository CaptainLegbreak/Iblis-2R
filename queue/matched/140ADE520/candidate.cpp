// iblis: std:c++17
#include <string.h>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) unsigned int __stdcall GetCurrentProcessId();

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// An operating-system error code.
struct SystemError_140B4C340
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140ADE520(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140ADE520(char* szMessage, unsigned long long nSize, const SystemError_140B4C340& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140ADE520(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140ADE520(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140ADE520(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140ADE520(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140B543B0(szMessage, nSize, tError.nCode);
}

// Appends szSource to the string in szDest, a buffer of nSize bytes, always terminating it; returns the length the
// result would have had with room enough (strlcat).
// 0x0000000140B4BB80
static __declspec(noinline) unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource)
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

void sub_0000000140B4C850(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140B4C850
// iblis: differs the size is a size_t

__forceinline unsigned long long StrCopy_140ADE520(char* szDest, unsigned long long nSize, const char* szSource)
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

__forceinline unsigned long long StrCat_140ADE520(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    return nDestLength + StrCopy_140ADE520(szDest + nDestLength, nRoom, szSource);
}

inline bool IsSlash_140ADE520(char c) { return c == '/' || c == '\\'; }

// Joins a relative path to a base path in the caller's buffer (an absolute one replaces it) and normalizes the result.
// 0x0000000140B4CA00
static __declspec(noinline) void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath)
{
    if (szBase && szBase != szOut)
        StrCopy_140ADE520(szOut, nSize, szBase);
    char* pEnd = szOut + strlen(szOut);
    if (pEnd > szOut)
    {
        if (pEnd[-1] == '\\')
            pEnd[-1] = '/';
        else if (pEnd[-1] != '/')
            StrCat_140ADE520(szOut, nSize, "/");
    }
    if (szPath && *szPath)
    {
        if (IsSlash_140ADE520(szPath[0]) || (szPath[1] == ':' && IsSlash_140ADE520(szPath[2])))
            *szOut = 0;
        sub_0000000140B4BB80(szOut, nSize, szPath);
    }
    sub_0000000140B4C850(szOut, nSize, szOut);
}
int sub_0000000140748930(char* szBuffer, const char* szFormat, ...);   // 0x0000000140748930
SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340

struct Counter_140ADE520
{
    volatile long nValue;
    Counter_140ADE520(long n) : nValue(n) {}
    long operator++() { return _InterlockedExchangeAdd(&nValue, 1) + 1; }
};

// Numbers the index files this process makes.
inline Counter_140ADE520& IndexCounter_140ADE520()
{
    static Counter_140ADE520 s_nIndex(0);
    return s_nIndex;
}

// Opens a new temporary index file, "<directory>/index_group.<process>.<number>", and returns its path.
// 0x0000000140ADE520
unsigned char sub_0000000140ADE520(const char* szDirectory, void* pUnused1, void* pUnused2, void** phFile, char* szPath)
{
    Counter_140ADE520& nIndex = IndexCounter_140ADE520();
    char szName[0x80];
    const unsigned int nProcess = GetCurrentProcessId();
    sub_0000000140748930(szName, "index_group.%u.%u", nProcess, ++nIndex);
    if (strlen(szDirectory) + strlen(szName) + 2 > 0x30C)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Path '%s' is too long to create index file.", szDirectory);
        return 3;
    }
    sub_0000000140B4CA00(szPath, 0x30C, szDirectory, szName);
    const SystemError_140B4C340 tError = sub_0000000140B4C340(phFile, szPath, 4, 0);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140ADE520(szMessage, sizeof(szMessage), tError);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to open index file for reading. Error (%u): %s", tError.nCode, szMessage);
        return 1;
    }
    return 0;
}
