// 0x0000000140B28910  opens a file from a UTF-8 path: converts it to a wide MAX_PATH buffer, then CreateFileW with the request's access, share, disposition and flags

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) void* __stdcall CreateFileW(const wchar_t* lpFileName, unsigned long dwDesiredAccess, unsigned long dwShareMode, void* lpSecurityAttributes, unsigned long dwCreationDisposition, unsigned long dwFlagsAndAttributes, void* hTemplateFile);

struct OpenRequest_140B28910
{
    const char* pszPath;                    // 0x00
    unsigned long dwDesiredAccess;          // 0x08
    unsigned long dwShareMode;              // 0x0C
    unsigned long dwCreationDisposition;    // 0x10
    unsigned long dwFlagsAndAttributes;     // 0x14
};

// 0x0000000140B28910
void* sub_0000000140B28910(const OpenRequest_140B28910* pRequest)
{
    wchar_t szPath[0x104];
    if (!MultiByteToWideChar(65001, 0, pRequest->pszPath, -1, szPath, 0x104))
        return (void*)-1;
    return CreateFileW(szPath, pRequest->dwDesiredAccess, pRequest->dwShareMode, nullptr, pRequest->dwCreationDisposition, pRequest->dwFlagsAndAttributes, nullptr);
}
