#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B5C390
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B5C390(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B5C390(char* szMessage, unsigned long long nSize, const SystemError_140B5C390& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B5C390(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B5C390(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B5C390(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B5C390(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

extern "C" __declspec(dllimport) int __stdcall FindNextFileW(void* hFind, void* pFindData);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* hFind);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned int nFlags, const wchar_t* wszFrom, int nFromSize, char* szTo, int nToSize, const char* szDefault, int* pUsedDefault);

struct FindData_140B5C390
{
    unsigned int nAttributes;           // 0x000
    char pad_004[0x28];
    wchar_t wszName[260];               // 0x02C
    char pad_234[0x1C];
};

struct FoundFile_140B5C390
{
    const char* szName;                 // 0x00
    bool bDirectory;                    // 0x08
};

// Lists the entries of a folder, with their names in UTF-8.
struct FileFinder_140B5C390
{
    FindData_140B5C390 tData;           // 0x000
    void* hFind;                        // 0x250
    char szName[260];                   // 0x258

    FileFinder_140B5C390();
    ~FileFinder_140B5C390()
    {
        if (hFind != (void*)-1)
            FindClose(hFind);
    }
    bool Next(FoundFile_140B5C390* pFile);
};
SystemError_140B5C390 sub_0000000140BC7AF0(FileFinder_140B5C390* pFinder, const char* szFolder);   // 0x0000000140BC7AF0
// iblis: differs its definition names a partial type for the same object and returns the error code as an int

inline FileFinder_140B5C390::FileFinder_140B5C390()
{
    memset(&tData, 0, sizeof(tData));
    hFind = (void*)-1;
    memset(szName, 0, sizeof(szName));
}

inline bool FileFinder_140B5C390::Next(FoundFile_140B5C390* pFile)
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

void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
SystemError_140B5C390 sub_0000000140BC6340(const char* szPath);   // 0x0000000140BC6340
// iblis: differs this unit's own types for the same values

template <unsigned long long N> inline void StrCopy_140B5C390(char (&szDest)[N], const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    unsigned long long nCopy = nLength < N - 1 ? nLength : N - 1;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
}

// The last dot of the last part of a path, unless it begins the name; the end of the text when there is none.
inline const char* Extension_140B5C390(const char* szPath)
{
    const char* pDot = nullptr;
    bool bStart = true;
    for (; *szPath; ++szPath)
    {
        if (*szPath == '/' || *szPath == '\\')
        {
            pDot = nullptr;
            bStart = true;
        }
        else if (*szPath == '.' && !bStart)
            pDot = szPath;
        else
            bStart = false;
    }
    return pDot ? pDot : szPath;
}

// Compares two texts byte by byte; the difference of the first bytes that differ.
inline int Compare_140B5C390(const char* szFirst, const char* szSecond)
{
    int nFirst = (unsigned char)*szFirst++;
    int nSecond = (unsigned char)*szSecond++;
    while (nFirst && nFirst == nSecond)
    {
        nFirst = (unsigned char)*szFirst++;
        nSecond = (unsigned char)*szSecond++;
    }
    return nFirst - nSecond;
}

// Whether a file belongs to the storage: an index, the data files or the shared memory.
inline bool IsStorageFile_140B5C390(const char* szName, char (&szStem)[0x30C])
{
    StrCopy_140B5C390(szStem, szName);
    *(char*)Extension_140B5C390(szStem) = 0;
    return Compare_140B5C390(Extension_140B5C390(szName), ".idx") == 0 || Compare_140B5C390(szStem, "data") == 0 || Compare_140B5C390(szStem, "shmem") == 0;
}

// Removes the storage's files from a folder; the result is the library's error code.
// 0x0000000140B5C390
int sub_0000000140B5C390(const char* szFolder)
{
    FileFinder_140B5C390 tFinder;
    const SystemError_140B5C390 tOpened = sub_0000000140BC7AF0(&tFinder, szFolder);
    if (tOpened.nCode != 0)
    {
        char szMessage[0x1000] = {};
        ErrorText_140B5C390(szMessage, sizeof(szMessage), tOpened);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Error opening directory '%s'. (reason: %s)", szFolder, szMessage);
        return 8;
    }
    else
    {
        char szPath[0x30C];
        SystemError_140B5C390 tError;
        {
            char szStem[0x30C] = {};
            FoundFile_140B5C390 tFile;
            for (;;)
            {
                if (!tFinder.Next(&tFile))
                    return 0;
                if (tFile.bDirectory || !IsStorageFile_140B5C390(tFile.szName, szStem))
                    continue;
                memset(szPath, 0, sizeof(szPath));
                sub_0000000140BC6E70(szPath, sizeof(szPath), szFolder, tFile.szName);
                tError = sub_0000000140BC6340(szPath);
                if (tError.nCode != 0)
                    break;
            }
        }
        {
            char szMessage[0x1000] = {};
            ErrorText_140B5C390(szMessage, sizeof(szMessage), tError);
            sub_0000000140BD1C10("casc", 4, "<>", 0, "Error removing file '%s'. (reason: %s)", szPath, szMessage);
            return 8;
        }
    }
}
