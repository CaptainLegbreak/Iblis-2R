// 0x0000000140B40610  lists a directory: every match of a UTF-8 pattern under a UTF-8 folder, minus "." and ".."
// and hidden or system entries, goes to the callback as size, attributes and UTF-8 name until it says stop.

typedef void* HANDLE;

struct _FILETIME
{
    unsigned long dwLowDateTime;
    unsigned long dwHighDateTime;
};

struct _WIN32_FIND_DATAW
{
    unsigned long dwFileAttributes;     // 0x000
    _FILETIME ftCreationTime;           // 0x004
    _FILETIME ftLastAccessTime;         // 0x00C
    _FILETIME ftLastWriteTime;          // 0x014
    unsigned long nFileSizeHigh;        // 0x01C
    unsigned long nFileSizeLow;         // 0x020
    unsigned long dwReserved0;          // 0x024
    unsigned long dwReserved1;          // 0x028
    wchar_t cFileName[260];             // 0x02C
    wchar_t cAlternateFileName[14];     // 0x234
};

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr,
    int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr,
    int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);
extern "C" __declspec(dllimport) HANDLE __stdcall FindFirstFileExW(const wchar_t* lpFileName, int fInfoLevelId, void* lpFindFileData,
    int fSearchOp, void* lpSearchFilter, unsigned long dwAdditionalFlags);
extern "C" __declspec(dllimport) int __stdcall FindNextFileW(HANDLE hFindFile, _WIN32_FIND_DATAW* lpFindFileData);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE hFindFile);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" int __cdecl wcscmp(const wchar_t* szA, const wchar_t* szB);
#pragma intrinsic(wcscmp)
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

struct DirectoryEntry_140B40610
{
    unsigned long long nSize;           // 0x00
    unsigned int nAttributes;           // 0x08
    char szName[260];                   // 0x0C
};

struct DirectoryCallable_140B40610
{
    virtual void Destroy(int nFlags);
    virtual bool Invoke(const DirectoryEntry_140B40610* pEntry);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    DirectoryCallable_140B40610* Get()
    {
        return bHeap ? (DirectoryCallable_140B40610*)(nValue & ~1ull) : (DirectoryCallable_140B40610*)this;
    }
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct DirectoryCallback_140B40610
{
    Tagged14005F1C0 tSlot;              // 0x00
    char aStorage[0x18];                // 0x08

    ~DirectoryCallback_140B40610()
    {
        if (DirectoryCallable_140B40610* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tSlot);
        }
    }

    bool operator()(const DirectoryEntry_140B40610* pEntry)
    {
        return tSlot.Get()->Invoke(pEntry);
    }
};

// 0x0000000140B40610
bool sub_0000000140B40610(const char* szFolder, const char* szPattern, DirectoryCallback_140B40610 tCallback)
{
    wchar_t szPath[260];
    int nLength = MultiByteToWideChar(0xFDE9, 0, szFolder, -1, szPath, 260);
    if (!nLength)
        return false;
    int nUsed = nLength - 1;
    if (nUsed > 0)
    {
        const wchar_t cLast = szPath[nUsed - 1];
        if (cLast != L'/' && cLast != L'\\')
        {
            szPath[nUsed] = L'\\';
            nUsed = nLength;
        }
    }
    if (!MultiByteToWideChar(0xFDE9, 0, szPattern, -1, &szPath[nUsed], 260 - nUsed))
        return false;

    _WIN32_FIND_DATAW tData;
    HANDLE hFind = FindFirstFileExW(szPath, 1, &tData, 0, nullptr, 0);
    if (hFind == (HANDLE)-1)
    {
        const unsigned long nError = GetLastError();
        return nError == 2 || nError == 3;
    }
    do
    {
        const wchar_t* szName = tData.cFileName;
        if (!wcscmp(szName, L".") || !wcscmp(szName, L".."))
            continue;
        DirectoryEntry_140B40610 tEntry;
        memset(tEntry.szName, 0, sizeof(tEntry.szName));
        tEntry.nSize = ((unsigned long long)tData.nFileSizeHigh << 32) | tData.nFileSizeLow;
        tEntry.nAttributes = tData.dwFileAttributes;
        if (tEntry.nAttributes & 6)
            continue;
        if (!WideCharToMultiByte(0xFDE9, 0, szName, -1, tEntry.szName, 260, nullptr, nullptr))
            continue;
        if (!tCallback(&tEntry))
        {
            FindClose(hFind);
            return false;
        }
    } while (FindNextFileW(hFind, &tData));
    FindClose(hFind);
    return true;
}
