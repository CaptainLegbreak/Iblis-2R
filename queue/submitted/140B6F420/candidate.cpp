// iblis: std:c++17
#include <string.h>

extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pSize);

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B6F420
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B6F420(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B6F420(char* szMessage, unsigned long long nSize, const SystemError_140B6F420& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B6F420(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B6F420(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B6F420(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B6F420(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

// The library's result code for a system error.
inline int ResultFromError_140B6F420(const SystemError_140B6F420& tError)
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

struct File_140B6F420
{
    void* hFile;

    bool Size(unsigned long long* pSize) const
    {
        long long nSize;
        if (!GetFileSizeEx(hFile, &nSize))
        {
            *pSize = 0;
            return false;
        }
        *pSize = nSize;
        return true;
    }
};

struct MappedRegion_140B6F420
{
    const void* pView;                  // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nOffset;         // 0x10
    void* hMapping;                     // 0x18
    void* hFile;                        // 0x20
};

struct KeyTable_140B6F420
{
    void* pAllocator;                   // 0x00
    char pad_0008[8];
    int nMode;                          // 0x10
    char pad_0014[4];
    MappedRegion_140B6F420 tRegion;     // 0x18
    char pad_0040[8];
    const void* pData;                  // 0x48
    unsigned int nSize;                 // 0x50
};

// The captures of the lambda that reads the whole table.
struct ReadTable_140B6F420
{
    KeyTable_140B6F420* pTable;         // 0x00
    unsigned long long* pSize;          // 0x08
    File_140B6F420* pFile;              // 0x10
};

SystemError_140B6F420 sub_0000000140BD02D0(MappedRegion_140B6F420* pRegion, File_140B6F420* pFile);   // 0x0000000140BD02D0
// iblis: differs the error code is a small struct here, and this caller sets no third or fourth argument
int sub_0000000140B6F690(ReadTable_140B6F420* pThis);   // 0x0000000140B6F690
int sub_0000000140B6F8E0(KeyTable_140B6F420* pThis);   // 0x0000000140B6F8E0

// Loads the key mapping table: its own copy in memory in mode 2, otherwise the file mapped.
// 0x0000000140B6F420
int sub_0000000140B6F420(KeyTable_140B6F420* pThis, File_140B6F420* pFile)
{
    unsigned long long nSize;
    pFile->Size(&nSize);
    if (nSize == 0 || nSize > 0xFFFFFFFF)
    {
        sub_0000000140BD1C10("casc", 4, "<>", 0, "Invalid KMT file size '%llu'.", nSize);
        return 9;
    }
    ReadTable_140B6F420 tRead = { pThis, &nSize, pFile };
    if (pThis->nMode == 2)
    {
        const int nResult = sub_0000000140B6F690(&tRead);
        if (nResult != 0)
            return nResult;
    }
    else
    {
        const SystemError_140B6F420 tError = sub_0000000140BD02D0(&pThis->tRegion, pFile);
        if (tError.nCode != 0)
        {
            char szMessage[0x100];
            ErrorText_140B6F420(szMessage, sizeof(szMessage), tError);
            sub_0000000140BD1C10("casc", 4, "<>", 0, "Failed to bind KMT shared memory. Error (%u): %s", tError.nCode, szMessage);
            const int nResult = ResultFromError_140B6F420(tError);
            return nResult;
        }
        pThis->pData = pThis->tRegion.pView;
        pThis->nSize = (unsigned int)pThis->tRegion.nSize;
    }
    return sub_0000000140B6F8E0(pThis);
}
