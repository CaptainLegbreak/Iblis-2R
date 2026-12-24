#include <string.h>

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// An operating-system error code.
struct SystemError_140AF1EF0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140AF1EF0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140AF1EF0(char* szMessage, unsigned long long nSize, const SystemError_140AF1EF0& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140AF1EF0(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140AF1EF0(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140AF1EF0(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140AF1EF0(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140B543B0(szMessage, nSize, tError.nCode);
}

extern "C" __declspec(dllimport) int __stdcall FindNextFileW(void* hFind, void* pFindData);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* hFind);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned int nFlags, const wchar_t* wszFrom, int nFromSize, char* szTo, int nToSize, const char* szDefault, int* pUsedDefault);

struct FindData_140AF1EF0
{
    unsigned int nAttributes;           // 0x000
    char pad_004[0x28];
    wchar_t wszName[260];               // 0x02C
    char pad_234[0x1C];
};

struct FoundFile_140AF1EF0
{
    const char* szName;                 // 0x00
    bool bDirectory;                    // 0x08
};

// Lists the entries of a folder, with their names in UTF-8.
struct FileFinder_140AF1EF0
{
    FindData_140AF1EF0 tData;           // 0x000
    void* hFind;                        // 0x250
    char szName[260];                   // 0x258

    FileFinder_140AF1EF0();
    ~FileFinder_140AF1EF0()
    {
        if (hFind != (void*)-1)
            FindClose(hFind);
    }
    bool Next(FoundFile_140AF1EF0* pFile);
};
SystemError_140AF1EF0 sub_0000000140B4D750(FileFinder_140AF1EF0* pFinder, const char* szFolder);   // 0x0000000140B4D750
// iblis: differs its definition names a partial type for the same object and returns the error code as an int

inline FileFinder_140AF1EF0::FileFinder_140AF1EF0()
{
    memset(&tData, 0, sizeof(tData));
    hFind = (void*)-1;
    memset(szName, 0, sizeof(szName));
}

inline bool FileFinder_140AF1EF0::Next(FoundFile_140AF1EF0* pFile)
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

struct String_140AF1EF0
{
    void* p0000;                        // 0x00
    unsigned char nFlags;               // 0x08, bit 0: the text is in the object
    union
    {
        const char* pText;              // 0x10
        char aText[8];
    };

    const char* Text() const { return nFlags & 1 ? aText : pText; }
};

struct IndexCleaner_140AF1EF0
{
    const String_140AF1EF0* pFolder;    // 0x00
    unsigned long long nKept;           // 0x08
};
bool sub_0000000140AF0E10(const char* szName);   // 0x0000000140AF0E10
void sub_0000000140AF0EA0(unsigned long long nKey, const char* szFolder);   // 0x0000000140AF0EA0
unsigned long long sub_0000000140B4BDC0(void* pOut, unsigned long long nOutSize, const char* szText, unsigned long long nLength);   // 0x0000000140B4BDC0

inline unsigned long long ReadBigEndian_140AF1EF0(const unsigned char* p)
{
    unsigned long long n = 0;
    for (int i = 0; i < 8; ++i)
        n = (n << 8) | p[i];
    return n;
}

// Handles every index file in the folder but the one that is kept.
// 0x0000000140AF1EF0
void sub_0000000140AF1EF0(IndexCleaner_140AF1EF0* pThis)
{
    if (pThis->nKept == 0)
        return;
    FileFinder_140AF1EF0 tFinder;
    const SystemError_140AF1EF0 tError = sub_0000000140B4D750(&tFinder, pThis->pFolder->Text());
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140AF1EF0(szMessage, sizeof(szMessage), tError);
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to open casc directory. Error (%u): %s", tError.nCode, szMessage);
        return;
    }
    FoundFile_140AF1EF0 tFile;
    while (tFinder.Next(&tFile))
    {
        if (tFile.bDirectory || !sub_0000000140AF0E10(tFile.szName))
            continue;
        unsigned char aNumber[8];
        if (sub_0000000140B4BDC0(aNumber, sizeof(aNumber), tFile.szName, 16) != 8)
            continue;
        const unsigned long long nNumber = ReadBigEndian_140AF1EF0(aNumber);
        if (nNumber != pThis->nKept)
            sub_0000000140AF0EA0(nNumber, pThis->pFolder->Text());
    }
}
