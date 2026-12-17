// Opens a file by UTF-8 path: converts the path to UTF-16 on the stack (as 0x140BCE8D0 does) and calls CreateFileW.
// nMode: 0/6 write (open always), 1/7 read-write (open always), 2 read, 3 read-write (open existing),
// 4 write, 5 read-write (create always); 6 and 7 then seek to the end (append).

typedef void* HANDLE;

extern "C" void* _alloca(unsigned __int64 nSize);
#pragma intrinsic(_alloca)

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateFileW(const wchar_t* lpFileName, unsigned long dwDesiredAccess, unsigned long dwShareMode, void* lpSecurityAttributes, unsigned long dwCreationDisposition, unsigned long dwFlagsAndAttributes, HANDLE hTemplateFile);
extern "C" __declspec(dllimport) unsigned long __stdcall SetFilePointer(HANDLE hFile, long lDistanceToMove, long* lpDistanceToMoveHigh, unsigned long dwMoveMethod);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

extern "C" size_t strlen(const char* szString);
#pragma intrinsic(strlen)

extern const int g_000000014165C98C;   // 0x000000014165C98C

// 0x0000000140BC66E0
int sub_0000000140BC66E0(HANDLE* phFile, const char* szPath, unsigned int nMode, unsigned int nFlags)
{
    unsigned long dwAccess;
    unsigned long dwDisposition;
    switch (nMode)
    {
    case 0:
    case 6:
        dwAccess = 0x40000000;
        dwDisposition = 4;
        break;
    case 2:
        dwAccess = 0x80000000;
        dwDisposition = 3;
        break;
    case 3:
        dwAccess = 0xC0000000;
        dwDisposition = 3;
        break;
    case 4:
        dwAccess = 0x40000000;
        dwDisposition = 2;
        break;
    case 5:
        dwAccess = 0xC0000000;
        dwDisposition = 2;
        break;
    case 1:
    case 7:
        dwAccess = 0xC0000000;
        dwDisposition = 4;
        break;
    default:
        return 0x57;
    }

    unsigned long dwFlags = 0x80 | ((nFlags & 2) ? 0x20000000 : 0);
    if (nFlags & 4)
        dwFlags |= 0x10000000;
    else if (nFlags & 8)
        dwFlags |= 0x08000000;

    wchar_t* pszPath = (wchar_t*)_alloca((strlen(szPath) + 1) * sizeof(wchar_t));
    MultiByteToWideChar(65001, 0, szPath, -1, pszPath, 0x3FFFFFFF);
    HANDLE hFile = CreateFileW(pszPath, dwAccess, 7, nullptr, dwDisposition, dwFlags, nullptr);
    *phFile = hFile;
    if (hFile == (HANDLE)-1)
        return GetLastError();
    if (nMode == 6 || nMode == 7)
        SetFilePointer(hFile, 0, nullptr, 2);
    return g_000000014165C98C;
}
