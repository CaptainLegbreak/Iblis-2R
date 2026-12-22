#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pSize);

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B6B950
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B6B950(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B6B950(char* szMessage, unsigned long long nSize, const SystemError_140B6B950& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B6B950(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B6B950(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B6B950(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B6B950(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

extern "C" __declspec(dllimport) int __stdcall FindNextFileW(void* hFind, void* pFindData);
extern "C" __declspec(dllimport) int __stdcall FindClose(void* hFind);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int nCodePage, unsigned int nFlags, const wchar_t* wszFrom, int nFromSize, char* szTo, int nToSize, const char* szDefault, int* pUsedDefault);

struct FindData_140B6B950
{
    unsigned int nAttributes;           // 0x000
    char pad_004[0x28];
    wchar_t wszName[260];               // 0x02C
    char pad_234[0x1C];
};

struct FoundFile_140B6B950
{
    const char* szName;                 // 0x00
    bool bDirectory;                    // 0x08
};

// Lists the entries of a folder, with their names in UTF-8.
struct FileFinder_140B6B950
{
    FindData_140B6B950 tData;           // 0x000
    void* hFind;                        // 0x250
    char szName[260];                   // 0x258

    FileFinder_140B6B950();
    ~FileFinder_140B6B950()
    {
        if (hFind != (void*)-1)
            FindClose(hFind);
    }
    bool Next(FoundFile_140B6B950* pFile);
};
SystemError_140B6B950 sub_0000000140BC7AF0(FileFinder_140B6B950* pFinder, const char* szFolder);   // 0x0000000140BC7AF0
// iblis: differs its definition names a partial type for the same object and returns the error code as an int

inline FileFinder_140B6B950::FileFinder_140B6B950()
{
    memset(&tData, 0, sizeof(tData));
    hFind = (void*)-1;
    memset(szName, 0, sizeof(szName));
}

inline bool FileFinder_140B6B950::Next(FoundFile_140B6B950* pFile)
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

extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text; an empty text when they don't fit.
inline void HexText_140B6B950(char* szOut, long long nCapacity, const unsigned char* pSource, long long nSize)
{
    if (szOut)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity;
        unsigned long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || (long long)(pEnd - pOut) < 2)
                break;
            const unsigned long long nByte = pSource[i];
            ++i;
            *pOut++ = g_00000001416A9258[nByte >> 4];
            *pOut++ = g_00000001416A9258[nByte & 15];
        }
        if (pOut != szOut + nSize * 2)
            *szOut = 0;
        else
            *pOut = 0;
    }
}


struct FileMaker_140B6B950
{
    char pad_0000[0x20];
    void* p0020;                        // 0x20
};

struct Storage_140B6B950
{
    void* p0000;                        // 0x00
    unsigned char nFlags;               // 0x08, bit 0: the text is in the object
    union
    {
        const char* pText;              // 0x10
        char aText[8];
    };
    char pad_0018[0xA10];
    FileMaker_140B6B950* pFiles;        // 0xA28

    const char* Text() const { return nFlags & 1 ? aText : pText; }
};

struct File_140B6B950
{
    void* hFile;                        // 0x00

    bool Size(unsigned long long* pSize) const
    {
        struct { long long nBytes; } tSize;   // being a struct decides the registers
        if (!GetFileSizeEx(hFile, &tSize.nBytes))
        {
            *pSize = 0;
            return false;
        }
        *pSize = tSize.nBytes;
        return true;
    }
    void Close()
    {
        if (hFile != (void*)-1)
        {
            CloseHandle(hFile);
            hFile = (void*)-1;
        }
    }
};

struct LruTable_140B6B950
{
    Storage_140B6B950* pStorage;        // 0x00
    unsigned long long nNumber;         // 0x08
    char pad_0010[8];
    File_140B6B950 tFile;               // 0x18
};
bool sub_0000000140B6AD80(const char* szName);   // 0x0000000140B6AD80
void sub_0000000140B6AE10(unsigned long long nKey, const char* szFolder);   // 0x0000000140B6AE10
unsigned long long sub_0000000140BC6160(void* pOut, unsigned long long nOutSize, const char* szText, unsigned long long nLength);   // 0x0000000140BC6160
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
unsigned char sub_0000000140B74FB0(void* pFiles, File_140B6B950* pFile, const char* szPath, unsigned char nMode);   // 0x0000000140B74FB0
extern const char* const g_0000000141D1C7D0[];   // 0x0000000141D1C7D0

inline unsigned long long ReadBigEndian_140B6B950(const unsigned char* p)
{
    unsigned long long n = 0;
    for (int i = 0; i < 8; ++i)
        n = (n << 8) | p[i];
    return n;
}

inline void StrCopy_140B6B950(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
    memcpy(szDest, szSource, nCopy);
    szDest[nCopy] = 0;
}

// A table's number: numbers wrap around, and 0 is none.
struct TableNumber_140B6B950
{
    unsigned long long nValue;

    TableNumber_140B6B950() : nValue(0) {}
    explicit TableNumber_140B6B950(unsigned long long n) : nValue(n) {}
};

inline const TableNumber_140B6B950& Later_140B6B950(const TableNumber_140B6B950& a, const TableNumber_140B6B950& b)
{
    if ((long long)(a.nValue - b.nValue) < 0)
        return b;
    return a;
}

// The number of the newest table file in the folder, or 0.
inline unsigned long long Newest_140B6B950(FileFinder_140B6B950& tFinder)
{
    TableNumber_140B6B950 tNewest;
    FoundFile_140B6B950 tFile;
    while (tFinder.Next(&tFile))
    {
        if (tFile.bDirectory || !sub_0000000140B6AD80(tFile.szName))
            continue;
        unsigned char aNumber[8];
        if (sub_0000000140BC6160(aNumber, sizeof(aNumber), tFile.szName, 16) != 8)
            continue;
        const TableNumber_140B6B950 tNumber = TableNumber_140B6B950(ReadBigEndian_140B6B950(aNumber));
        if (tNewest.nValue == 0)
            tNewest = tNumber;
        else
            tNewest = Later_140B6B950(tNewest, tNumber);
    }
    return tNewest.nValue;
}

// The file name of a table: its number in big-endian hex, then ".lru".
inline void TableName_140B6B950(char* szName, unsigned long long nNumber)
{
    const unsigned long long nSwapped = _byteswap_uint64(nNumber);
    HexText_140B6B950(szName, 20, (const unsigned char*)&nSwapped, 8);
    memcpy(szName + 16, ".lru", 5);
}

// Opens the newest LRU table file of the storage's folder; the result is the library's error code.
// 0x0000000140B6B950
int sub_0000000140B6B950(LruTable_140B6B950* pThis, unsigned int* pSize)
{
    *pSize = 0;
    FileFinder_140B6B950 tFinder;
    const SystemError_140B6B950 tError = sub_0000000140BC7AF0(&tFinder, pThis->pStorage->Text());
    int nResult;
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B6B950(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to open casc directory. Error (%u): %s", tError.nCode, szMessage);
        return 3;
    }
    nResult = 8;
    {
        pThis->nNumber = Newest_140B6B950(tFinder);
        if (pThis->nNumber == 0)
            nResult = 3;
        else
        {
            char szName[0x15];
            TableName_140B6B950(szName, pThis->nNumber);
            char szPath[0x30C];
            sub_0000000140BC6E70(szPath, sizeof(szPath), pThis->pStorage->Text(), szName);
            const unsigned char nOpened = sub_0000000140B74FB0(pThis->pStorage->pFiles->p0020, &pThis->tFile, szPath, 2);
            if (nOpened != 0)
            {
                char szMessage[0x100];
                StrCopy_140B6B950(szMessage, sizeof(szMessage), g_0000000141D1C7D0[nOpened]);
                sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to open LRU Table file. Error (%u): %s", (unsigned int)nOpened, szMessage);
            }
            else
            {
                unsigned long long nSize;
                if (pThis->tFile.Size(&nSize) && nSize >= 2 && nSize <= 0xFFFFFFFF)
                {
                    *pSize = (unsigned int)nSize;
                    return 0;
                }
                pThis->tFile.Close();
            }
            sub_0000000140B6AE10(pThis->nNumber, pThis->pStorage->Text());
            pThis->nNumber = 0;
        }
    }
    return nResult;
}
