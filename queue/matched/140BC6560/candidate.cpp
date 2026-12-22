#include <string.h>
#include <malloc.h>
typedef unsigned int uint32_t;
struct D2FileTimeStrc { uint32_t dwLowDateTime; uint32_t dwHighDateTime; };
struct FileAttributeData_140BC6560
{
    uint32_t dwFileAttributes;              // 0x00
    D2FileTimeStrc tCreationTime;           // 0x04
    D2FileTimeStrc tLastAccessTime;         // 0x0C
    D2FileTimeStrc tLastWriteTime;          // 0x14
    uint32_t nFileSizeHigh;                 // 0x1C
    uint32_t nFileSizeLow;                  // 0x20
};
union D2LargeTimeStrc { struct { uint32_t dwLow; uint32_t dwHigh; }; unsigned long long qwValue; };
struct FileInfo_140BC6560
{
    uint32_t nFlags;                        // 0x00  1 = directory, 2 = hidden, 4 = read-only
    unsigned long long nSize;               // 0x08
    unsigned long long nCreationTime;       // 0x10
    unsigned long long nLastAccessTime;     // 0x18
    unsigned long long nLastWriteTime;      // 0x20
};
extern "C" __declspec(dllimport) int MultiByteToWideChar(unsigned int, unsigned long, const char*, int, wchar_t*, int);
// The unnamed import slot takes a wide path, 0 and a 36-byte record that reads as WIN32_FILE_ATTRIBUTE_DATA, so it is
// taken to be GetFileAttributesExW.
extern "C" __declspec(dllimport) int GetFileAttributesExW(const wchar_t* szPath, int nLevel, FileAttributeData_140BC6560* pData);   // 0x00000001415DC6D8
extern "C" __declspec(dllimport) unsigned long GetLastError();
extern const int g_000000014165C98C;   // 0x000000014165C98C

static inline unsigned long long ToNanoseconds(const D2FileTimeStrc& tTime)
{
    D2LargeTimeStrc tValue;
    tValue.dwHigh = tTime.dwHighDateTime;
    tValue.dwLow = tTime.dwLowDateTime;
    return (tValue.qwValue - 116444736000000000ull) * 100;
}

// Reads the flags, size and times (nanoseconds since 1970) of the file at a UTF-8 path; returns the success code or the
// system error.
// 0x0000000140BC6560
unsigned long sub_0000000140BC6560(const char* szPath, FileInfo_140BC6560* pInfo)
{
    FileAttributeData_140BC6560 tData = {};
    unsigned long long nLength = strlen(szPath);
    wchar_t* szWide = (wchar_t*)_alloca((nLength + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, szPath, -1, szWide, 0x3fffffff);
    if (!GetFileAttributesExW(szWide, 0, &tData))
        return GetLastError();
    pInfo->nFlags = 0;
    if (tData.dwFileAttributes & 2)
        pInfo->nFlags |= 2;
    if (tData.dwFileAttributes & 1)
        pInfo->nFlags |= 4;
    if (tData.dwFileAttributes & 0x10)
    {
        pInfo->nFlags |= 1;
        pInfo->nSize = 0;
    }
    else
    {
        D2LargeTimeStrc tSize;
        tSize.dwHigh = tData.nFileSizeHigh;
        tSize.dwLow = tData.nFileSizeLow;
        pInfo->nSize = tSize.qwValue;
    }
    pInfo->nCreationTime = ToNanoseconds(tData.tCreationTime);
    pInfo->nLastAccessTime = ToNanoseconds(tData.tLastAccessTime);
    pInfo->nLastWriteTime = ToNanoseconds(tData.tLastWriteTime);
    return g_000000014165C98C;
}
