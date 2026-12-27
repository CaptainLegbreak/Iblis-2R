extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);         // 0x00000001414E2C00
extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess();   // 0x000000014154EA78
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned long dwFlags, const wchar_t* szWide,
    int nWide, char* szMulti, int nMulti, const char* szDefault, int* pUsedDefault);   // 0x000000014154EA90
wchar_t* sub_00000001414E2B18(const wchar_t* sz, wchar_t ch);   // 0x00000001414E2B18

typedef void* (*DbgProc)();

struct DbgHelpStrc
{
    void* hModule;
    int nRefs;
    DbgProc pStackWalk64;
    DbgProc pSymFunctionTableAccess64;
    DbgProc pSymGetLineFromAddrW64;
    DbgProc pSymGetModuleBase64;
    DbgProc pSymGetModuleInfoW64;
    DbgProc pSymGetOptions;
    DbgProc pSymGetSymFromAddr64;
    DbgProc pSymInitializeW;
    DbgProc pSymCleanup;
    DbgProc pSymSetOptions;
    DbgProc pSymEnumerateModulesW64;
    DbgProc pSymEnumerateSymbolsW64;
    DbgProc pMiniDumpWriteDump;
};

extern DbgHelpStrc g_0000000141D64560;   // 0x0000000141D64560

// The parts of dbghelp.h that a symbol lookup needs.
struct _IMAGEHLP_MODULEW64
{
    unsigned long SizeOfStruct;             // 0x000
    unsigned long long BaseOfImage;         // 0x008
    unsigned long ImageSize;                // 0x010
    unsigned long TimeDateStamp;            // 0x014
    unsigned long CheckSum;                 // 0x018
    unsigned long NumSyms;                  // 0x01C
    int SymType;                            // 0x020
    wchar_t ModuleName[32];                 // 0x024
    wchar_t ImageName[256];                 // 0x064
    wchar_t LoadedImageName[256];           // 0x264
    wchar_t LoadedPdbName[256];             // 0x464
    unsigned long CVSig;                    // 0x664
    wchar_t CVData[780];                    // 0x668
    unsigned long PdbSig;                   // 0xC80
    unsigned char PdbSig70[16];             // 0xC84
    unsigned long PdbAge;                   // 0xC94
    int PdbUnmatched;                       // 0xC98
    int DbgUnmatched;                       // 0xC9C
    int LineNumbers;                        // 0xCA0
    int GlobalSymbols;                      // 0xCA4
    int TypeInfo;                           // 0xCA8
    int SourceIndexed;                      // 0xCAC
    int Publics;                            // 0xCB0
    unsigned long MachineType;              // 0xCB4
    unsigned long Reserved;                 // 0xCB8
};
static_assert(sizeof(_IMAGEHLP_MODULEW64) == 0xCC0, "");

struct _IMAGEHLP_SYMBOL64
{
    unsigned long SizeOfStruct;             // 0x00
    unsigned long long Address;             // 0x08
    unsigned long Size;                     // 0x10
    unsigned long Flags;                    // 0x14
    unsigned long MaxNameLength;            // 0x18
    char Name[1];                           // 0x1C
};

struct _IMAGEHLP_LINEW64
{
    unsigned long SizeOfStruct;             // 0x00
    void* Key;                              // 0x08
    unsigned long LineNumber;               // 0x10
    wchar_t* FileName;                      // 0x18
    unsigned long long Address;             // 0x20
};

typedef int (__stdcall *SymGetModuleInfoW64Fn)(void* hProcess, unsigned long long qwAddr, _IMAGEHLP_MODULEW64* pModuleInfo);
typedef int (__stdcall *SymGetSymFromAddr64Fn)(void* hProcess, unsigned long long qwAddr, unsigned long long* pDisplacement,
    _IMAGEHLP_SYMBOL64* pSymbol);
typedef int (__stdcall *SymGetLineFromAddrW64Fn)(void* hProcess, unsigned long long qwAddr, unsigned long* pDisplacement,
    _IMAGEHLP_LINEW64* pLine);

static inline void CopySafe(char* szDest, const char* szSource, unsigned long long nSize)
{
    const unsigned long long nSourceLength = strlen(szSource);
    const unsigned long long nLength = nSourceLength < nSize - 1 ? nSourceLength : nSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

static __forceinline const wchar_t* PathFileName(const wchar_t* szPath)
{
    if (const wchar_t* sz = sub_00000001414E2B18(szPath, L'/'))
    {
        szPath = sz + 1;
    }
    if (const wchar_t* sz = sub_00000001414E2B18(szPath, L'\\'))
    {
        szPath = sz + 1;
    }
    if (const wchar_t* sz = sub_00000001414E2B18(szPath, L':'))
    {
        szPath = sz + 1;
    }
    return szPath;
}

// Names the module, the symbol and the source line of a code address. The result is 0, or 1, 2 and 4 for the module, the
// line and the symbol that could not be found.
// 0x0000000140B5A380
int sub_0000000140B5A380(unsigned long long qwAddress, char* szModule, unsigned long long nModuleSize, char* szSymbol,
    unsigned long long nSymbolSize, unsigned long long* pSymbolDisplacement, char* szFileName, int nFileNameSize, unsigned long* pLineNumber)
{
    int nErrors = 0;

    _IMAGEHLP_MODULEW64 tModule = {};
    tModule.SizeOfStruct = sizeof(tModule);
    SymGetModuleInfoW64Fn const pfnGetModuleInfoW64 = (SymGetModuleInfoW64Fn)g_0000000141D64560.pSymGetModuleInfoW64;
    if (pfnGetModuleInfoW64(GetCurrentProcess(), qwAddress, &tModule))
    {
        WideCharToMultiByte(65001, 0, PathFileName(tModule.ImageName), -1, szModule, 0x20, nullptr, nullptr);
    }
    else
    {
        CopySafe(szModule, "<unknown module>", 0x20);
        nErrors |= 1;
    }

    *szFileName = 0;
    *pLineNumber = 0;

    char aBuffer[0x120] = {};
    _IMAGEHLP_SYMBOL64* pSymbol = (_IMAGEHLP_SYMBOL64*)aBuffer;
    pSymbol->SizeOfStruct = sizeof(_IMAGEHLP_SYMBOL64);
    pSymbol->Address = qwAddress;
    pSymbol->MaxNameLength = 0x100;
    unsigned long long qwDisplacement;
    SymGetSymFromAddr64Fn const pfnGetSymFromAddr64 = (SymGetSymFromAddr64Fn)g_0000000141D64560.pSymGetSymFromAddr64;
    if (pfnGetSymFromAddr64(GetCurrentProcess(), qwAddress, &qwDisplacement, pSymbol))
    {
        CopySafe(szSymbol, pSymbol->Name, 0x100);
        *pSymbolDisplacement = qwDisplacement;

        _IMAGEHLP_LINEW64 tLine = {};
        tLine.SizeOfStruct = sizeof(tLine);
        unsigned long dwDisplacement;
        SymGetLineFromAddrW64Fn const pfnGetLineFromAddrW64 = (SymGetLineFromAddrW64Fn)g_0000000141D64560.pSymGetLineFromAddrW64;
        if (pfnGetLineFromAddrW64(GetCurrentProcess(), qwAddress, &dwDisplacement, &tLine))
        {
            qwDisplacement = dwDisplacement;
            WideCharToMultiByte(65001, 0, PathFileName(tLine.FileName), -1, szFileName, 0x104, nullptr, nullptr);
            *pLineNumber = tLine.LineNumber;
        }
        else
        {
            nErrors |= 2;
        }
    }
    else
    {
        CopySafe(szSymbol, "<unknown symbol>", 0x100);
        *pSymbolDisplacement = 0;
        nErrors |= 4;
    }
    return nErrors;
}
