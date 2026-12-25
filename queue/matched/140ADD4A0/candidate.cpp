#include <string.h>
#include <malloc.h>
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_140B4BD10
{
extern const char g_00000001415C32E8[];   // 0x00000001415C32E8

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140B4BD10
static __declspec(noinline) long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001415C32E8[pSource[i] >> 4];
            *pOut++ = g_00000001415C32E8[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}
}

namespace Known_140B4BB80
{
extern "C" unsigned long long strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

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
}

namespace Known_140B4CA00
{
#pragma intrinsic(strlen)

void sub_0000000140B4C850(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140B4C850
// iblis: differs this unit's own types for the same values

__forceinline unsigned long long StrCopy(char* szDest, unsigned long long nSize, const char* szSource)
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

__forceinline unsigned long long StrCat(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    return nDestLength + StrCopy(szDest + nDestLength, nRoom, szSource);
}

inline bool IsSlash(char c) { return c == '/' || c == '\\'; }

// Joins a relative path to a base path in the caller's buffer (an absolute one replaces it) and normalizes the result.
// 0x0000000140B4CA00
static __declspec(noinline) void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath)
{
    if (szBase && szBase != szOut)
        StrCopy(szOut, nSize, szBase);
    char* pEnd = szOut + strlen(szOut);
    if (pEnd > szOut)
    {
        if (pEnd[-1] == '\\')
            pEnd[-1] = '/';
        else if (pEnd[-1] != '/')
            StrCat(szOut, nSize, "/");
    }
    if (szPath && *szPath)
    {
        if (IsSlash(szPath[0]) || (szPath[1] == ':' && IsSlash(szPath[2])))
            *szOut = 0;
        Known_140B4BB80::sub_0000000140B4BB80((char*)szOut, (unsigned long long)nSize, (const char*)szPath);
    }
    sub_0000000140B4C850(szOut, nSize, szOut);
}
}



void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// An operating-system error code.
struct SystemError_140B4C340
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140ADD4A0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140ADD4A0(char* szMessage, unsigned long long nSize, const SystemError_140B4C340& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140ADD4A0(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140ADD4A0(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140ADD4A0(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140ADD4A0(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140B543B0(szMessage, nSize, tError.nCode);
}

SystemError_140B4C340 sub_0000000140B4C340(void** phFile, const char* szPath, unsigned int nMode, unsigned int nFlags);   // 0x0000000140B4C340

// An index file of the CDN: its key, which also names it, and its handle.
struct CdnIndex_140ADD4A0
{
    unsigned char aKey[16];                 // 0x00
    void* hFile;                            // 0x10

    unsigned char Open(const char* szFolder, unsigned int nMode);
};

// The length of a folder's name with a slash at its end.
inline unsigned int FolderLength_140ADD4A0(const char* szFolder)
{
    unsigned int nLength = (unsigned int)strlen(szFolder);
    if (nLength && szFolder[nLength - 1] != '/' && szFolder[nLength - 1] != '\\')
        ++nLength;
    return nLength;
}

// Opens the index file in a folder; the result is the library's error code.
// 0x0000000140ADD4A0
unsigned char CdnIndex_140ADD4A0::Open(const char* szFolder, unsigned int nMode)
{
    char szPath[0x30C];
    if (FolderLength_140ADD4A0(szFolder) + 0x26 >= sizeof(szPath))
    {
        szPath[0] = 0;
        sub_0000000140B57020("tact", 4, "<>", 0, "Path is too long to open index file: %s", szFolder);
        return 3;
    }
    char szName[0x20 + sizeof(".index")];
    Known_140B4BD10::sub_0000000140B4BD10(szName, sizeof(szName), aKey, sizeof(aKey));

    memcpy(szName + 0x20, ".index", 7);

    Known_140B4CA00::sub_0000000140B4CA00(szPath, sizeof(szPath), szFolder, szName);
    const SystemError_140B4C340 tError = sub_0000000140B4C340(&hFile, szPath, nMode, 0);
    if (tError.nCode != 0)
    {
        if (tError.nCode == 2)
            return 7;
        char szMessage[0x100];
        ErrorText_140ADD4A0(szMessage, sizeof(szMessage), tError);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to open CDN Index '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
        return 1;
    }
    return 0;
}
