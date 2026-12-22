#include <string.h>
#include <malloc.h>
// Known code of a callee: like the image's link step, the compiler then knows which registers it leaves alone.
namespace Known_140BC60B0
{
extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140BC60B0
static __declspec(noinline) long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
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
            *pOut++ = g_00000001416A9258[pSource[i] >> 4];
            *pOut++ = g_00000001416A9258[pSource[i] & 0xF];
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

namespace Known_140BC5F20
{
extern "C" unsigned long long strlen(const char* sz);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(strlen)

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
}

namespace Known_140BC6E70
{
#pragma intrinsic(strlen)

void sub_0000000140BC6CC0(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140BC6CC0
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
// 0x0000000140BC6E70
static __declspec(noinline) void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath)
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
        Known_140BC5F20::sub_0000000140BC5F20((char*)szOut, (unsigned long long)nSize, (const char*)szPath);
    }
    sub_0000000140BC6CC0(szOut, nSize, szOut);
}
}

namespace Known_140BC6340
{
extern "C" __declspec(dllimport) int MultiByteToWideChar(unsigned int,unsigned long,const char*,int,wchar_t*,int);
extern "C" __declspec(dllimport) int DeleteFileW(const wchar_t*);
extern "C" __declspec(dllimport) int SetFileAttributesW(const wchar_t*,unsigned long);
extern "C" __declspec(dllimport) unsigned long GetLastError();
extern const int g_000000014165C98C; // 0x000000014165C98C
// Non-original inferred UTF8 file-removal wrapper; this candidate is compiled only, never executed.
// 0x0000000140BC6340
static __declspec(noinline) unsigned long sub_0000000140BC6340(const char*path){unsigned long long length=strlen(path);auto wide=(wchar_t*)_alloca((length+1)*sizeof(wchar_t));MultiByteToWideChar(65001,0,path,-1,wide,0x3fffffff);if(DeleteFileW(wide))return g_000000014165C98C;if(GetLastError()==5){SetFileAttributesW(wide,128);if(DeleteFileW(wide))return g_000000014165C98C;}return GetLastError();}
}

// 0x0000000140B41C80  does "<dir>/<hex of the 16-byte key>.index" exist?
extern const int g_000000014165C98C;   // 0x000000014165C98C

// 0x0000000140B41C80
bool sub_0000000140B41C80(const char* szDir, void* pKey)
{
    char szPath[0x30C];
    unsigned int nLength = (unsigned int)strlen(szDir);
    if (nLength && szDir[nLength - 1] != '/' && szDir[nLength - 1] != '\\')
        ++nLength;
    if (nLength + 0x26 >= 0x30C)
    {
        szPath[0] = 0;
    }
    else
    {
        char szName[0x27];
        Known_140BC60B0::sub_0000000140BC60B0((char*)szName, (unsigned long long)((void*)0x27), (const unsigned char*)pKey, (unsigned long long)16);
        memcpy(szName + 32, ".index", 7);
        Known_140BC6E70::sub_0000000140BC6E70((char*)szPath, (unsigned long long)0x30C, (const char*)szDir, (const char*)szName);
    }
    return Known_140BC6340::sub_0000000140BC6340((const char*)szPath) != (unsigned long)g_000000014165C98C;
}
