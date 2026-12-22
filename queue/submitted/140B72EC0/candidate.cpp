#include <stdlib.h>
#include <string.h>

extern const char g_00000001416A9258[];   // 0x00000001416A9258

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B72EC0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B72EC0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B72EC0(char* szMessage, unsigned long long nSize, const SystemError_140B72EC0& tError)
{
    if (tError.nCode == 0)
        CopyLiteral_140B72EC0(szMessage, "Success");
    else if (tError.nCode == 122)
        CopyLiteral_140B72EC0(szMessage, "Result too large");
    else if (tError.nCode == 87)
        CopyLiteral_140B72EC0(szMessage, "Invalid argument");
    else if (tError.nCode == 1)
        CopyLiteral_140B72EC0(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

// Writes bytes as lower-case hex text; an empty text when they don't fit.
inline void HexText_140B72EC0(char* szOut, long long nCapacity, const unsigned char* pSource, long long nSize)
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
    HexText_140B72EC0(szOut + 2, 12, (const unsigned char*)&nSwapped, 4);
    memcpy(szOut + 10, ".idx", 5);
}
void sub_0000000140BC6E70(char* szOut, unsigned long long nSize, const char* szBase, const char* szPath);   // 0x0000000140BC6E70
SystemError_140B72EC0 sub_0000000140BC66E0(void* pFile, const char* szPath, int nMode, int nFlags);   // 0x0000000140BC66E0

// The library's result code for a system error.
inline int ResultFromError_140B72EC0(const SystemError_140B72EC0& tError)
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

struct Table_140B72EC0
{
    unsigned int nVersion;              // 0x00
    char pad_0004[4];
    void* pFile;                        // 0x08
};

struct Tables_140B72EC0
{
    char pad_0000[8];
    const char* szDirectory;            // 0x08
    int nAccess;                        // 0x10
    char pad_0014[4];
    Table_140B72EC0 tTables[16];        // 0x18
};

// Opens the backing file of one table and remembers its version.
// 0x0000000140B72EC0
int sub_0000000140B72EC0(Tables_140B72EC0* pThis, unsigned int nTable, unsigned int nVersion, bool bCreate)
{
    char szName[0x10];
    sub_0000000140B722B0(szName, nTable, nTable, nVersion);
    char szPath[0x30C];
    sub_0000000140BC6E70(szPath, sizeof(szPath), pThis->szDirectory, szName);
    int nMode = bCreate * 2 + 1;
    if (pThis->nAccess == 2)
        nMode = 2;
    const SystemError_140B72EC0 tError = sub_0000000140BC66E0(&pThis->tTables[nTable].pFile, szPath, nMode, 0);
    if (tError.nCode != 0)
    {
        char szMessage[0x100];
        ErrorText_140B72EC0(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to open backing table file '%s'. Error (%u): %s", szPath, tError.nCode, szMessage);
        return ResultFromError_140B72EC0(tError);
    }
    pThis->tTables[nTable].nVersion = nVersion;
    return 0;
}
