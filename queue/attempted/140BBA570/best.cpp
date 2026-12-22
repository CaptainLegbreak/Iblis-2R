// Puts UTF-8 text on the clipboard as Unicode text: converts it into a new shareable global block, then empties the
// clipboard and hands the block over. Returns true when the clipboard took it; the block is freed otherwise.
typedef void* HANDLE;
typedef void* HWND;
typedef int BOOL;
extern "C" __declspec(dllimport) BOOL __stdcall OpenClipboard(HWND hWndNewOwner);
extern "C" __declspec(dllimport) BOOL __stdcall CloseClipboard();
extern "C" __declspec(dllimport) BOOL __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) HANDLE __stdcall SetClipboardData(unsigned int uFormat, HANDLE hMem);
extern "C" __declspec(dllimport) HANDLE __stdcall GlobalAlloc(unsigned int uFlags, unsigned long long dwBytes);
extern "C" __declspec(dllimport) HANDLE __stdcall GlobalFree(HANDLE hMem);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(HANDLE hMem);
extern "C" __declspec(dllimport) BOOL __stdcall GlobalUnlock(HANDLE hMem);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern void* g_0000000141F26598;   // 0x0000000141F26598

// 0x0000000140BBA570
bool sub_0000000140BBA570(const char* szText)
{
    const long long nLength = MultiByteToWideChar(65001, 0, szText, -1, nullptr, 0);
    if (!nLength)
        return false;
    HANDLE hData = GlobalAlloc(0x2042, nLength * 2);
    if (!hData)
        return false;
    wchar_t* wszText = (wchar_t*)GlobalLock(hData);
    if (wszText)
    {
        MultiByteToWideChar(65001, 0, szText, -1, wszText, (int)nLength);
        GlobalUnlock(hData);
        if (OpenClipboard((HWND)g_0000000141F26598))
        {
            if (EmptyClipboard())
            {
                SetClipboardData(13, hData);
                CloseClipboard();
                return true;
            }
            CloseClipboard();
        }
    }
    GlobalFree(hData);
    return false;
}
