#include <stdlib.h>
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);
extern const char g_00000001416A9258[];   // 0x00000001416A9258

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B72C20
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B72C20(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B72C20(char* szMessage, unsigned long long nSize, const SystemError_140B72C20& tError)
{
    if (tError.nCode == 0)
        CopyLiteral_140B72C20(szMessage, "Success");
    else if (tError.nCode == 122)
        CopyLiteral_140B72C20(szMessage, "Result too large");
    else if (tError.nCode == 87)
        CopyLiteral_140B72C20(szMessage, "Invalid argument");
    else if (tError.nCode == 1)
        CopyLiteral_140B72C20(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

// Writes bytes as lower-case hex text; an empty text when they don't fit.
inline void HexText_140B72C20(char* szOut, long long nCapacity, const unsigned char* pSource, long long nSize)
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

// The file name of an index table: its number as one hex digit and its version as eight, then ".idx".
// The second parameter is never read, and the call in 0x140B72EC0 sets nothing for it.
// 0x0000000140B722B0
static __declspec(noinline) void sub_0000000140B722B0(char* szOut, unsigned int nUnused, unsigned int nTable, unsigned int nVersion)
{
    szOut[0] = '0';
    szOut[1] = nTable < 16 ? g_00000001416A9258[nTable] : 0;
    const unsigned int nSwapped = _byteswap_ulong(nVersion);
    HexText_140B72C20(szOut + 2, 12, (const unsigned char*)&nSwapped, 4);
    memcpy(szOut + 10, ".idx", 5);
}
// Appends szSource to the string in szDest, a buffer of nSize bytes, always terminating it; returns the length the
// result would have had with room enough (strlcat).
// 0x0000000140BC5F20
static __declspec(noinline) unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    char* pEnd = szDest + nDestLength;
    struct { unsigned long long v; } nSourceLengthHeld;   // non-original: a one-member struct decides the register
    nSourceLengthHeld.v = strlen(szSource);
    if (nRoom)
    {
        unsigned long long nCopy = nSourceLengthHeld.v < nRoom - 1 ? nSourceLengthHeld.v : nRoom - 1;
        memcpy(pEnd, szSource, nCopy);
        pEnd[nCopy] = 0;
    }
    return nSourceLengthHeld.v + nDestLength;
}

void sub_0000000140BC6CC0(char* szOut, unsigned long long nSize, const char* szPath);   // 0x0000000140BC6CC0
// iblis: differs the size is a size_t

__forceinline unsigned long long StrCopy_140B72C20(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    if (nSize)
    {
        unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}

__forceinline unsigned long long StrCat_140B72C20(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nDestLength = strlen(szDest);
    unsigned long long nRoom = nSize > nDestLength ? nSize - nDestLength : 0;
    return nDestLength + StrCopy_140B72C20(szDest + nDestLength, nRoom, szSource);
}

inline bool IsSlash_140B72C20(char c) { return c == '/' || c == '\\'; }

// Joins a relative path to a base path in the caller's buffer (an absolute one replaces it) and normalizes the result.
// 0x0000000140BC6E70
static __declspec(noinline) void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath)
{
    if (szBase && szBase != szOut)
        StrCopy_140B72C20(szOut, nSize, szBase);
    char* pEnd = szOut + strlen(szOut);
    if (pEnd > szOut)
    {
        if (pEnd[-1] == '\\')
            pEnd[-1] = '/';
        else if (pEnd[-1] != '/')
            StrCat_140B72C20(szOut, nSize, "/");
    }
    if (szPath && *szPath)
    {
        if (IsSlash_140B72C20(szPath[0]) || (szPath[1] == ':' && IsSlash_140B72C20(szPath[2])))
            *szOut = 0;
        sub_0000000140BC5F20(szOut, nSize, szPath);
    }
    sub_0000000140BC6CC0(szOut, nSize, szOut);
}
SystemError_140B72C20 sub_0000000140BC66E0(void* pFile, const char* szPath, int nMode, int nFlags);   // 0x0000000140BC66E0

// The library's result code for a system error.
inline int ResultFromError_140B72C20(const SystemError_140B72C20& tError)
{
    switch (tError.nCode)
    {
    case 0:
        return 0;
    case 5:
        return 20;
    case 112:
        return 7;
    default:
        return 8;
    }
}

// Owns a file handle.
struct File_140B72C20
{
    void* hFile;

    File_140B72C20() : hFile((void*)-1) {}
    ~File_140B72C20() { Close(); }
    void Close()
    {
        if (hFile != (void*)-1)
            CloseHandle(hFile);
    }
    void Take(File_140B72C20& o)
    {
        Close();
        hFile = o.hFile;
        o.hFile = (void*)-1;
    }
};

struct Table_140B72C20
{
    unsigned int nVersion;              // 0x00
    char pad_0004[4];
    File_140B72C20 tFile;               // 0x08
};

struct Tables_140B72C20
{
    char pad_0000[8];
    const char* szDirectory;            // 0x08
    int nAccess;                        // 0x10
    char pad_0014[4];
    Table_140B72C20 tTables[16];        // 0x18
};

struct Bucket_140B72C20
{
    char pad_0000[0x40];
    void* p0040;                        // 0x40
};

unsigned int sub_0000000140B6DA80(Bucket_140B72C20* pBucket, File_140B72C20* pFile, int nAccess, unsigned int nTable, void* p4);   // 0x0000000140B6DA80
extern const char* const g_0000000141D1C710[];   // 0x0000000141D1C710

// The path of a table's backing file for a version.
inline void TablePath_140B72C20(char* szPath, unsigned long long nSize, const Tables_140B72C20* pThis, unsigned int nTable, unsigned int nVersion)
{
    char szName[0x10];
    sub_0000000140B722B0(szName, sizeof(szName), nTable, nVersion);
    sub_0000000140BC6E70(szPath, nSize, pThis->szDirectory, szName);
}

// Opens a table's backing file for a version and hands it to the table.
inline int OpenTable_140B72C20(Tables_140B72C20* pThis, Table_140B72C20& tTable, const char* szPath, unsigned int nVersion)
{
    File_140B72C20 tFile;
    const SystemError_140B72C20 tError = sub_0000000140BC66E0(&tFile, szPath, pThis->nAccess == 2 ? 2 : 3, 0);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B72C20(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to open refresh target table file '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
        return ResultFromError_140B72C20(tError);
    }
    tTable.nVersion = nVersion;
    tTable.tFile.Take(tFile);
    return 0;
}

// Moves a table to the backing file of a newer version.
// 0x0000000140B72C20
int sub_0000000140B72C20(Tables_140B72C20* pThis, unsigned int nTable, unsigned int nVersion, Bucket_140B72C20* pBucket)
{
    Table_140B72C20& tTable = pThis->tTables[nTable];
    if (tTable.nVersion == nVersion)
        return 0;
    if (tTable.nVersion > nVersion)
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Invalid refresh sequence number. Current '%u' Target '%u'", tTable.nVersion, nVersion);
        return 1;
    }
    char szPath[0x30C];
    TablePath_140B72C20(szPath, sizeof(szPath), pThis, nTable, nVersion);
    const int nResult = OpenTable_140B72C20(pThis, tTable, szPath, nVersion);
    if (nResult == 0)
    {
        const unsigned int nBound = sub_0000000140B6DA80(pBucket, &tTable.tFile, pThis->nAccess, nTable, pBucket->p0040);
        if (nBound != 0)
            sub_0000000140BD1C10("casc", 4, "<>", 0, "Cannot bind to new backing file '%s'. Error (%u): %s", szPath, nBound, g_0000000141D1C710[nBound]);
    }
    return nResult;
}
