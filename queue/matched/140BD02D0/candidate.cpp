// Maps a whole file into memory for reading and writing: checks the region is unused and the file handle valid
// with a non-zero size, caches the allocation granularity once, creates a read/write mapping and a view of all of
// it, and keeps a duplicate of the file handle. Returns 0x57 for a bad region, handle or size, the last error when
// the mapping or the view fails, and the success code otherwise.
#include <windows.h>

extern const int g_000000014165C98C;   // 0x000000014165C98C
// Allocation granularity, -1 until read.
extern long long g_0000000141D334B8;   // 0x0000000141D334B8

struct MappedRegion_140BD02D0
{
    char* pView;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nOffset;             // 0x10
    HANDLE hMapping;                        // 0x18
    HANDLE hFile;                           // 0x20, duplicate of the mapped file's handle
};

// 0x0000000140BD02D0
int sub_0000000140BD02D0(MappedRegion_140BD02D0* pRegion, HANDLE* phFile, int nUnused, unsigned long long nSize)
{
    if (pRegion->pView || pRegion->nSize || pRegion->hMapping || pRegion->hFile != INVALID_HANDLE_VALUE)
        return ERROR_INVALID_PARAMETER;
    if (*phFile == INVALID_HANDLE_VALUE)
        return ERROR_INVALID_PARAMETER;
    if (!GetFileSizeEx(*phFile, (LARGE_INTEGER*)&nSize))
        return ERROR_INVALID_PARAMETER;
    struct { unsigned long long v; } nFileSizeHeld;   // non-original: a one-member struct decides the register
    nFileSizeHeld.v = nSize;
    if (!nFileSizeHeld.v)
        return ERROR_INVALID_PARAMETER;
    if (g_0000000141D334B8 < 0)
    {
        SYSTEM_INFO tInfo;
        GetSystemInfo(&tInfo);
        g_0000000141D334B8 = tInfo.dwAllocationGranularity;
    }
    pRegion->nSize = nFileSizeHeld.v;
    pRegion->nOffset = 0;
    pRegion->hMapping = CreateFileMappingW(*phFile, nullptr, PAGE_READWRITE, (DWORD)(nFileSizeHeld.v >> 32), (DWORD)nFileSizeHeld.v, nullptr);
    if (pRegion->hMapping)
    {
        char* pView = (char*)MapViewOfFile(pRegion->hMapping, FILE_MAP_WRITE, 0, 0, nFileSizeHeld.v);
        pRegion->pView = pView;
        if (!pView)
        {
            CloseHandle(pRegion->hMapping);
            pRegion->hMapping = nullptr;
            pRegion->nSize = 0;
            pRegion->nOffset = 0;
        }
        else
        {
            pRegion->pView = pView + pRegion->nOffset;
            HANDLE hTarget = GetCurrentProcess();
            HANDLE hFile = *phFile;
            HANDLE hSource = GetCurrentProcess();
            DuplicateHandle(hSource, hFile, hTarget, &pRegion->hFile, 0, FALSE, DUPLICATE_SAME_ACCESS);
            return g_000000014165C98C;
        }
    }
    return GetLastError();
}
