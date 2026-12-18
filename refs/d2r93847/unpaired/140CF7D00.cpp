// 0x0000000140CF7D00  clipboard text
// D2R-only: puts a UTF-8 string on the Windows clipboard as CF_UNICODETEXT (converted twice through
// MultiByteToWideChar: once for the length, once into the GlobalAlloc'd buffer; the buffer is freed if
// SetClipboardData refuses it). The first argument is not used.

extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* hWndNewOwner);
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) void* __stdcall SetClipboardData(unsigned int uFormat, void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int uFlags, unsigned long long dwBytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* hMem);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* hMem);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* hMem);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);

// 0x0000000140CF7D00
void sub_0000000140CF7D00(void* pUnused, const char* szText)
{
    if (OpenClipboard(nullptr))
    {
        const int nLength = MultiByteToWideChar(65001, 0, szText, -1, nullptr, 0);
        void* hMemory = GlobalAlloc(2, nLength * sizeof(wchar_t));
        if (hMemory)
        {
            wchar_t* wszText = static_cast<wchar_t*>(GlobalLock(hMemory));
            MultiByteToWideChar(65001, 0, szText, -1, wszText, nLength);
            GlobalUnlock(hMemory);
            EmptyClipboard();
            if (!SetClipboardData(13, hMemory))
            {
                GlobalFree(hMemory);
            }
        }

        CloseClipboard();
    }
}
