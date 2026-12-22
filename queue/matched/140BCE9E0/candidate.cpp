#include <malloc.h>
#include <string.h>
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned, const char*, int, wchar_t*, int);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t*, unsigned long, unsigned long, void*, unsigned long, unsigned long, void*);
extern "C" __declspec(dllimport) int __stdcall ReadDirectoryChangesW(void*, void*, unsigned long, int, unsigned long, unsigned long*, struct _OVERLAPPED*, void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);

struct _OVERLAPPED
{
    unsigned long long aWords[4];
};

// Watches a directory for changes.
struct DirectoryWatch_140BCE9E0
{
    char szPath[0x618];                     // 0x000
    unsigned char bSubtree;                          // 0x618
    char unk0x619[0x37];
    bool bClosed;                           // 0x650
    void* hDirectory;                       // 0x658
    void* hEvent;                           // 0x660
    _OVERLAPPED tOverlapped;                // 0x668
    char unk0x688[8];
    char aBuffer[0x1000];                   // 0x690

    __forceinline void Close()
    {
        if (hDirectory != (void*)-1)
            CloseHandle(hDirectory);
        if (hEvent)
            CloseHandle(hEvent);
        bClosed = true;
    }
    __forceinline bool Read()
    {
        tOverlapped = _OVERLAPPED();
        return ReadDirectoryChangesW(hDirectory, aBuffer, sizeof(aBuffer), bSubtree ? 1 : 0, 0x1B, 0, &tOverlapped, 0) != 0;
    }
};

__forceinline void* OpenDirectory(const char* szPath)
{
    const unsigned long long nLength = strlen(szPath);
    wchar_t* wszPath = (wchar_t*)_alloca((nLength + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, szPath, -1, wszPath, 0x3FFFFFFF);
    return CreateFileW(wszPath, 1, 7, 0, 3, 0x42000000, 0);
}

// Opens the directory and asks for the first batch of changes; closes everything when that fails.
// 0x0000000140BCE9E0
bool sub_0000000140BCE9E0(DirectoryWatch_140BCE9E0* pWatch)
{
    pWatch->hDirectory = OpenDirectory(pWatch->szPath);
    if (pWatch->hDirectory == (void*)-1)
        return false;
    if (!pWatch->Read())
    {
        pWatch->Close();
        return false;
    }
    return true;
}
