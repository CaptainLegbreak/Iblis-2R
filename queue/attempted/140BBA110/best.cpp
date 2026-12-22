// Opens a UTF-8 address in the default browser: percent escapes are decoded in place, then the shell is asked to
// open it; if it refuses and this is not a file:// address, the program that opens a temporary .html file is started with it.
#include <string.h>

typedef struct HWND__* HWND;
typedef struct HINSTANCE__* HINSTANCE;

struct _SHELLEXECUTEINFOW
{
    unsigned long cbSize;           // 0x00
    unsigned long fMask;            // 0x04
    HWND hwnd;                      // 0x08
    const wchar_t* lpVerb;          // 0x10
    const wchar_t* lpFile;          // 0x18
    const wchar_t* lpParameters;    // 0x20
    const wchar_t* lpDirectory;     // 0x28
    int nShow;                      // 0x30
    HINSTANCE hInstApp;             // 0x38
    void* lpIDList;                 // 0x40
    const wchar_t* lpClass;         // 0x48
    void* hkeyClass;                // 0x50
    unsigned long dwHotKey;         // 0x58
    void* hIcon;                    // 0x60
    void* hProcess;                 // 0x68
};

extern "C" __declspec(dllimport) HWND __stdcall GetForegroundWindow();
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr,
    int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long dwErrCode);
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
extern "C" __declspec(dllimport) int __stdcall DeleteFileW(const wchar_t* lpFileName);
extern "C" __declspec(dllimport) unsigned long __stdcall GetTempPathW(unsigned long nBufferLength, wchar_t* lpBuffer);
extern "C" __declspec(dllimport) int __stdcall ShellExecuteExW(_SHELLEXECUTEINFOW* pExecInfo);
extern "C" __declspec(dllimport) HINSTANCE __stdcall FindExecutableW(const wchar_t* lpFile, const wchar_t* lpDirectory, wchar_t* lpResult);
extern "C" int __cdecl fclose(struct _iobuf* pFile);

wchar_t* sub_00000001415710DC(const wchar_t* szText, wchar_t cFind);   // 0x00000001415710DC
// iblis: differs the link folded the wide-character twin of this formatter into it
int sub_00000001400644A0(wchar_t (&szBuffer)[0x104], const wchar_t* szFormat, ...);   // 0x00000001400644A0
// iblis: differs this caller uses the returned stream
struct _iobuf* sub_0000000141582414(const wchar_t* szFileName, const wchar_t* szMode);   // 0x0000000141582414

extern const unsigned char g_00000001416A9140[128];   // 0x00000001416A9140

static __declspec(thread) int g_LastError_140BBA110;

inline bool DecodeEscapes_140BBA110(wchar_t* szText)
{
    wchar_t* pOut;
    wchar_t* pDest = pOut = sub_00000001415710DC(szText, L'%');
    if (!pDest)
        return true;
    const wchar_t* pSource = pOut;
    for (; wchar_t c = *pSource++; pOut = pDest)
    {
        if (c == L'%')
        {
            wchar_t cHigh = *pSource++;
            if (cHigh < 1 || cHigh > 0x7F)
                return false;
            wchar_t cLow = *pSource++;
            if (cLow < 1 || cLow > 0x7F)
                return false;
            c = g_00000001416A9140[cHigh];
            c <<= 4;
            c |= g_00000001416A9140[cLow];
        }
        *pOut = c;
        pDest = pOut + 1;
    }
    *pDest = 0;
    return true;
}

// 0x0000000140BBA110
bool sub_0000000140BBA110(void* pUnused, const char* szUrl)
{
    if (!szUrl || !*szUrl)
        return false;

    HWND hWnd = GetForegroundWindow();
    wchar_t szWideUrl[1024];
    if (!MultiByteToWideChar(0xFDE9, 0, szUrl, -1, szWideUrl, 1024))
    {
        g_LastError_140BBA110 = 87;
        SetLastError(87);
        return false;
    }
    if (!DecodeEscapes_140BBA110(szWideUrl))
        return false;

    _SHELLEXECUTEINFOW tInfo = { sizeof(tInfo), 0, hWnd, L"open", szWideUrl, nullptr, nullptr, 1 };
    if (!ShellExecuteExW(&tInfo))
    {
        if (!strncmp(szUrl, "file://", 7))
            return false;
        wchar_t szTempPath[260];
        if (!GetTempPathW(260, szTempPath))
            return false;
        wchar_t szTempFile[260];
        sub_00000001400644A0(szTempFile, L"%sTempHTMLFile%x.html", szTempPath, GetTickCount64());
        struct _iobuf* pFile = sub_0000000141582414(szTempFile, L"wb");
        if (!pFile)
            return false;
        fclose(pFile);
        wchar_t szProgram[260];
        HINSTANCE hResult = FindExecutableW(szTempFile, nullptr, szProgram);
        DeleteFileW(szTempFile);
        if ((long long)hResult <= 32)
            return false;
        tInfo = { sizeof(tInfo), 0, hWnd, L"open", szProgram, szWideUrl, nullptr, 1 };
        if (!ShellExecuteExW(&tInfo))
            return false;
    }
    return true;
}
