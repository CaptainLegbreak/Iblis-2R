// Reads the clipboard's Unicode text and returns it as a new UTF-8 string from the process allocator, or null when
// the clipboard can't be opened or holds no text.
typedef void* HANDLE;
typedef void* HWND;
typedef int BOOL;

extern "C" __declspec(dllimport) BOOL __stdcall OpenClipboard(HWND hWndNewOwner);
extern "C" __declspec(dllimport) BOOL __stdcall CloseClipboard();
extern "C" __declspec(dllimport) HANDLE __stdcall GetClipboardData(unsigned int uFormat);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(HANDLE hMem);
extern "C" __declspec(dllimport) BOOL __stdcall GlobalUnlock(HANDLE hMem);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr, int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, BOOL* lpUsedDefaultChar);

struct HWND__;
extern HWND__* g_0000000141F26598;   // 0x0000000141F26598

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct AllocatorObject_140BBA460;
typedef void* (*AllocateFn_140BBA460)(AllocatorObject_140BBA460* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_140BBA460
{
    void* pSlot0;
    AllocateFn_140BBA460 pfnAllocate;   // 0x08
};
struct AllocatorObject_140BBA460
{
    AllocatorTable_140BBA460* pTable;
};

// 0x0000000140BBA460
char* sub_0000000140BBA460()
{
    if (!OpenClipboard((HWND)((void*)g_0000000141F26598)))
        return nullptr;

    char* szResult;
    const wchar_t* wszText;
    HANDLE hData = GetClipboardData(13);
    if (hData && (wszText = (const wchar_t*)GlobalLock(hData)) != nullptr)
    {
        szResult = nullptr;
        const long long nLength = WideCharToMultiByte(65001, 0, wszText, -1, nullptr, 0, nullptr, nullptr);
        if (nLength)
        {
            AllocatorObject_140BBA460* pAllocator = (AllocatorObject_140BBA460*)sub_0000000140BB4BD0();
            AllocateFn_140BBA460 pfnAllocate = pAllocator->pTable->pfnAllocate;
            char* szBuffer = (char*)pfnAllocate(pAllocator, nLength, 16);
            WideCharToMultiByte(65001, 0, wszText, -1, szBuffer, (int)nLength, nullptr, nullptr);
            szResult = szBuffer;
        }
        GlobalUnlock(hData);
    }
    else
        szResult = nullptr;
    CloseClipboard();
    return szResult;
}
