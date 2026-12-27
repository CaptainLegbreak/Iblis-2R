// iblis: tls:exe
// Opens a file named by a UTF-8 path in a UTF-8 mode: both are widened (MAX_PATH and 32 characters) and passed to
// fopen_s. A missing path or mode sets error 87 (invalid parameter); any failure returns null.
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags,
    const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
struct _iobuf;
typedef _iobuf FILE;
extern "C" int __cdecl fopen_s(FILE** pFile, const wchar_t* filename, const wchar_t* mode);   // 0x00000001414F3D00

static __declspec(thread) int g_LastError_140B408A0;

// 0x0000000140B408A0
FILE* sub_0000000140B408A0(const char* szPath, const char* szMode)
{
    if (!szPath)
    {
        g_LastError_140B408A0 = 87;
        SetLastError(87);
        return nullptr;
    }
    if (!szMode)
    {
        g_LastError_140B408A0 = 87;
        SetLastError(87);
        return nullptr;
    }
    wchar_t wszPath[260];
    wchar_t wszMode[32];
    int nPath = MultiByteToWideChar(65001, 0, szPath, -1, wszPath, 260);
    int nMode = MultiByteToWideChar(65001, 0, szMode, -1, wszMode, 32);
    if (!nPath || !nMode)
        return nullptr;
    FILE* pFile;
    if (fopen_s(&pFile, wszPath, wszMode))
        return nullptr;
    return pFile;
}
