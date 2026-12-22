extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B64D80
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B64D80(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B64D80(char* szMessage, unsigned long long nSize, const SystemError_140B64D80& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B64D80(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B64D80(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B64D80(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B64D80(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

extern "C" __declspec(dllimport) int __stdcall FindNextFileW(void* hFind, void* pFindData);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* hFind);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned int nFlags, const wchar_t* wszFrom, int nFromSize, char* szTo, int nToSize, const char* szDefault, int* pUsedDefault);

struct FindData_140B64D80
{
    unsigned int nAttributes;           // 0x000
    char pad_004[0x28];
    wchar_t wszName[260];               // 0x02C
    char pad_234[0x1C];
};

struct FoundFile_140B64D80
{
    const char* szName;                 // 0x00
    bool bDirectory;                    // 0x08
};

// Lists the entries of a folder, with their names in UTF-8.
struct FileFinder_140B64D80
{
    FindData_140B64D80 tData;           // 0x000
    void* hFind;                        // 0x250
    char szName[260];                   // 0x258

    FileFinder_140B64D80();
    ~FileFinder_140B64D80()
    {
        if (hFind != (void*)-1)
            FindClose(hFind);
    }
    bool Next(FoundFile_140B64D80* pFile);
};
SystemError_140B64D80 sub_0000000140BC7AF0(FileFinder_140B64D80* pFinder, const char* szFolder);   // 0x0000000140BC7AF0
// iblis: differs its definition names a partial type for the same object and returns the error code as an int

inline FileFinder_140B64D80::FileFinder_140B64D80()
{
    memset(&tData, 0, sizeof(tData));
    hFind = (void*)-1;
    memset(szName, 0, sizeof(szName));
}

inline bool FileFinder_140B64D80::Next(FoundFile_140B64D80* pFile)
{
    for (;;)
    {
        if (szName[0] != 0)
        {
            if (!FindNextFileW(hFind, &tData))
            {
                GetLastError();
                return false;
            }
        }
        if (!WideCharToMultiByte(65001, 0, tData.wszName, -1, szName, sizeof(szName), nullptr, nullptr))
            return false;
        if (szName[0] == '.' && (szName[1] == 0 || (szName[1] == '.' && szName[2] == 0)))
            continue;
        pFile->szName = szName;
        pFile->bDirectory = (tData.nAttributes >> 4) & 1;
        return true;
    }
}

int sub_0000000140BC6020(const char*, const char*, unsigned long long);   // 0x0000000140BC6020
bool sub_0000000140BCED40(const char* szText, unsigned long long nLength, unsigned int* pValue, bool* pOverflow);   // 0x0000000140BCED40

inline bool IsDigit_140B64D80(char c)
{
    return (unsigned char)(c - '0') <= 9;
}

// Is it the name of a data file, "data.000" to "data.9999"?
inline bool IsDataFileName_140B64D80(const char* szName)
{
    constexpr char szPrefix[] = { 'd', 'a', 't', 'a', '.', 0 };
    if (sub_0000000140BC6020(szName, szPrefix, 5) != 0)
        return false;
    if (!IsDigit_140B64D80(szName[5]) || !IsDigit_140B64D80(szName[6]) || !IsDigit_140B64D80(szName[7]))
        return false;
    return szName[8] == 0 || (IsDigit_140B64D80(szName[8]) && szName[9] == 0);
}

// Marks the numbers of the data files that a folder holds, and counts them.
// 0x0000000140B64D80
bool sub_0000000140B64D80(const char* szFolder, void* pUnused, bool* pPresent, unsigned int* pCount)
{
    memset(pPresent, 0, 0x3FF);
    *pCount = 0;
    FileFinder_140B64D80 tFinder;
    const SystemError_140B64D80 tError = sub_0000000140BC7AF0(&tFinder, szFolder);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B64D80(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to open directory %s. Error (%u): %s", szFolder, tError.nCode, szMessage);
        return false;
    }
    FoundFile_140B64D80 tFile;
    while (tFinder.Next(&tFile))
    {
        if (tFile.bDirectory || !IsDataFileName_140B64D80(tFile.szName))
            continue;
        const char* szNumber = tFile.szName + 5;
        unsigned int nNumber;
        bool bOverflow;
        sub_0000000140BCED40(szNumber, strlen(szNumber), &nNumber, &bOverflow);
        if (nNumber < 0x3FF && !pPresent[nNumber])
        {
            pPresent[nNumber] = true;
            ++*pCount;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (bOverflow) { _ReadWriteBarrier(); }

        }
    }
    return true;
}
