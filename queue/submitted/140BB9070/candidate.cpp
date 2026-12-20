// 0x0000000140BB9070  stores the UTF-8 image path of a process in a global buffer; true when a path was read.

typedef unsigned long DWORD;
typedef int BOOL;
typedef void* HANDLE;
typedef wchar_t* LPWSTR;
typedef const wchar_t* LPCWSTR;
typedef char* LPSTR;
typedef const char* LPCCH;
typedef unsigned int UINT;

extern "C" __declspec(dllimport) HANDLE __stdcall OpenProcess(DWORD dwDesiredAccess, BOOL bInheritHandle, DWORD dwProcessId);
extern "C" __declspec(dllimport) DWORD __stdcall K32GetProcessImageFileNameW(HANDLE hProcess, LPWSTR lpImageFileName, DWORD nSize);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(UINT CodePage, DWORD dwFlags, LPCWSTR lpWideCharStr, int cchWideChar, LPSTR lpMultiByteStr, int cbMultiByte, LPCCH lpDefaultChar, BOOL* lpUsedDefaultChar);
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);

extern char g_0000000141EF9010[0x800];   // 0x0000000141EF9010

// 0x0000000140BB9070
bool sub_0000000140BB9070(DWORD nProcessId)
{
    HANDLE hProcess = OpenProcess(0x410, 0, nProcessId);
    if (!hProcess)
        return false;
    wchar_t szPath[0x400] = {};
    DWORD nLength = K32GetProcessImageFileNameW(hProcess, szPath, 0x400);
    WideCharToMultiByte(65001, 0, szPath, -1, g_0000000141EF9010, 0x800, nullptr, nullptr);
    CloseHandle(hProcess);
    return nLength != 0;
}
