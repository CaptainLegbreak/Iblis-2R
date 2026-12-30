extern "C" void* memset(void*, int, unsigned __int64);   // 0x00000001414E2C00
struct ExecuteInfo_14005F1C0
{
    unsigned int cbSize;                    // 0x00
    unsigned int fMask;                     // 0x04
    void* hwnd;                             // 0x08
    const char* lpVerb;                     // 0x10
    const char* lpFile;                     // 0x18
    const char* lpParameters;               // 0x20
    const char* lpDirectory;                // 0x28
    int nShow;                              // 0x30
    void* hInstApp;                         // 0x38
    void* lpIDList;                         // 0x40
    const char* lpClass;                    // 0x48
    void* hkeyClass;                        // 0x50
    unsigned int dwHotKey;                  // 0x58
    void* hIcon;                            // 0x60
    void* hProcess;                         // 0x68
};
extern "C" __declspec(dllimport) int __stdcall ShellExecuteExA(ExecuteInfo_14005F1C0* pInfo);   // 0x000000014154EC30
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);   // 0x000000014154EAA8

int sub_0000000140B57420(char* szBuffer, unsigned __int64 nSize, const char* szFormat, ...);   // 0x0000000140B57420
void sub_000000014075F260(char* szPath);   // 0x000000014075F260
extern char gszLogPrefix[];   // 0x0000000141C1BF10
void sub_0000000140B4CA00(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140B4CA00
void sub_000000014074F2F0(const char* szProduct, const char* szVersion);   // 0x000000014074F2F0
int sub_000000014005F740(char* szBuffer, const char* szFormat, ...);   // 0x000000014005F740
int sub_0000000140B3B3D0(void* pThis, char* pBuffer, unsigned long long nBufferSize);   // 0x0000000140B3B3D0
unsigned long long sub_0000000140B3B480(char* szPath);   // 0x0000000140B3B480
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
int sub_000000014005DAD0(int nArg1, void* pArg2);   // 0x000000014005DAD0

inline void LOG_SetFolder(const char* szPath)
{
    char szFolder[0x30C];
    sub_000000014075F260(szFolder);
    sub_0000000140B4CA00(gszLogPrefix, 0x104, szFolder, szPath);
}

// Cuts a path off behind its last separator; one that has none, or only the root's, is cut to the root.
__forceinline void OsPathStripFilename(char* szPath)
{
    char* pEnd = szPath;
    char* p = szPath;
    int c = *p++;
    while (c)
    {
        if (c == '/' || c == '\\')
            pEnd = p;
        c = *p++;
    }
    if (pEnd != szPath)
    {
        // non-original: a struct of one member; it decides which register the value is kept in.
        struct Kept_pRoot
        {
            char* v;
        };
        Kept_pRoot tPRoot;
        tPRoot.v = szPath + sub_0000000140B3B480(szPath);
        char*& pRoot = tPRoot.v;
        if (pEnd < pRoot)
        {
            *pRoot = 0;
            return;
        }
    }
    *pEnd = 0;
}

__forceinline void OsGetExeFolder(char* szPath, unsigned int nSize)
{
    sub_0000000140B3B3D0(nullptr, szPath, nSize);
    OsPathStripFilename(szPath);
}

inline void OsRequestDxDiag()
{
    char szParameters[0x30C];
    memset(szParameters, 0, sizeof(szParameters));
    int nLength = sub_000000014005F740(szParameters, "/t \"");
    OsGetExeFolder(&szParameters[nLength], (unsigned int)(sizeof(szParameters) - nLength));
    sub_0000000140B4BB80(szParameters, sizeof(szParameters), "dxdiag.txt\"");
    ExecuteInfo_14005F1C0 tInfo = { sizeof(tInfo) };
    tInfo.fMask = 0x540;
    tInfo.lpVerb = "open";
    tInfo.lpFile = "dxdiag";
    tInfo.lpParameters = szParameters;
    if (!ShellExecuteExA(&tInfo))
        sub_0000000140B57020("Boot", 4, "<>", 0, "Unable to request dxdiag report, it will be missing from errors.");
    if (tInfo.hProcess)
        CloseHandle(tInfo.hProcess);
}

// Sets up the log and the crash reports, has a DirectX report written next to the program and runs the game.
// 0x000000014005F1C0
int sub_000000014005F1C0(int nArg1, void* pArg2)
{
    char szVersion[20];
    sub_0000000140B57420(szVersion, sizeof(szVersion), "v%d.%02d", 1, 17);
    LOG_SetFolder("D2");
    sub_000000014074F2F0("Diablo II: Resurrected", szVersion);
    OsRequestDxDiag();
    return sub_000000014005DAD0(nArg1, pArg2);
}
