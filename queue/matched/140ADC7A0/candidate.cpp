#include <string.h>

extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* hFile, long long* pSize);

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140B543B0

// An operating-system error code.
struct SystemError_140ADC7A0
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140ADC7A0(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140ADC7A0(char* szMessage, unsigned long long nSize, const SystemError_140ADC7A0& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140ADC7A0(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140ADC7A0(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140ADC7A0(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140ADC7A0(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140B543B0(szMessage, nSize, tError.nCode);
}

struct Overlapped_140ADC7A0
{
    unsigned long long nInternal;
    unsigned long long nInternalHigh;
    unsigned int nOffset;
    unsigned int nOffsetHigh;
    void* hEvent;
};
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, Overlapped_140ADC7A0* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

extern const int g_000000014157AB8C;   // 0x000000014157AB8C

struct File_140ADC7A0
{
    void* hFile;

    // Reads at an offset; reading past the end isn't an error. The number of bytes read comes back through pRead.
    SystemError_140ADC7A0 ReadAt(unsigned long long nOffset, void* pData, unsigned int nSize, unsigned int* pRead) const
    {
        unsigned int nRead;
        Overlapped_140ADC7A0 tOverlapped = {};
        tOverlapped.nOffset = (unsigned int)nOffset;
        tOverlapped.nOffsetHigh = (unsigned int)(nOffset >> 32);
        if (!ReadFile(hFile, pData, nSize, &nRead, &tOverlapped) && GetLastError() != 38)
        {
            *pRead = 0;
            const SystemError_140ADC7A0 tError = { GetLastError() };
            return tError;
        }
        *pRead = nRead;
        return (*(const SystemError_140ADC7A0*)&g_000000014157AB8C);
    }
};

struct Hooks_140AC6E00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
    void* (*pfnAlloc)(void* pContext, unsigned long long nFlags, unsigned long long nSize, int nAlign, bool bZero, const char* szFile, int nLine);   // 0x08
    void* pContext;                                                                                                                                  // 0x10
};
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0
// iblis: differs this unit's own types for the same values

struct SizedFile_140ADC7A0 : File_140ADC7A0
{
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
};

struct Key_140ADC7A0
{
    unsigned long long a[2];
};

struct Footer_140ADC7A0
{
    unsigned char aHash[7];
    unsigned char nHashSize;            // 0x07
    unsigned char aRest[12];
};

struct IndexFile_140ADC7A0
{
    Key_140ADC7A0 tKey;                 // 0x00
    SizedFile_140ADC7A0 tFile;          // 0x10
    Footer_140ADC7A0 tFooter;           // 0x18
    unsigned int nPageSize;             // 0x2C
    char pad_0030[8];
    unsigned int nPages;                // 0x38
    unsigned int nLastKeysSize;         // 0x3C
    unsigned int nHashesSize;           // 0x40
    char pad_0044[4];
    void* pTables;                      // 0x48
};

void sub_0000000140ADD400(IndexFile_140ADC7A0* pThis);   // 0x0000000140ADD400
// iblis: differs this unit's own types for the same values
unsigned char sub_0000000140ADD4A0(IndexFile_140ADC7A0* pThis, const char* szDirectory, int nMode);   // 0x0000000140ADD4A0
// iblis: differs this unit's own types for the same values
unsigned char sub_0000000140ADD6B0(IndexFile_140ADC7A0* pThis);   // 0x0000000140ADD6B0
// iblis: differs this unit's own types for the same values
unsigned char sub_0000000140ADD890(IndexFile_140ADC7A0* pThis, unsigned int nSize);   // 0x0000000140ADD890
// iblis: differs this unit's own types for the same values

// Opens the index file of a key and reads its footer and tables.
__forceinline unsigned char Load_140ADC7A0(IndexFile_140ADC7A0* pThis, const char* szDirectory)
{
    unsigned char nResult = sub_0000000140ADD4A0(pThis, szDirectory, 2);
    if (nResult != 0)
        return nResult;
    unsigned long long nSize;
    pThis->tFile.Size(&nSize);
    if (nSize < sizeof(Footer_140ADC7A0))
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to read CDN Index footer. Expected at least %u bytes, but only got %llu", (unsigned int)sizeof(Footer_140ADC7A0), nSize);
        return 8;
    }
    unsigned int nRead;
    const SystemError_140ADC7A0 tFooterError = pThis->tFile.ReadAt(nSize - sizeof(Footer_140ADC7A0), &pThis->tFooter, sizeof(Footer_140ADC7A0), &nRead);
    if (tFooterError.nCode != 0 || nRead != sizeof(Footer_140ADC7A0))
    {
        char szMessage[0x100];
        ErrorText_140ADC7A0(szMessage, sizeof(szMessage), tFooterError);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to read CDN Index footer. Error (%u): %s", tFooterError.nCode, szMessage);
        return 1;
    }
    nResult = sub_0000000140ADD6B0(pThis);
    if (nResult != 0)
        return nResult;
    const unsigned int nPagesSize = pThis->nPages * pThis->nPageSize;
    const unsigned int nTablesSize = pThis->tFooter.nHashSize + pThis->nHashesSize + pThis->nLastKeysSize;
    const unsigned int nExpected = nPagesSize + (unsigned int)sizeof(Footer_140ADC7A0) + nTablesSize;
    if (nSize != nExpected)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Invalid CDN Index file size. Expected %u bytes, but got %llu.", nExpected, nSize);
        return 8;
    }
    Hooks_140AC6E00* pHooks = sub_0000000140AB60C0();
    pThis->pTables = pHooks->pfnAlloc(pHooks->pContext, 0, nTablesSize, 16, true, "", 0);
    const SystemError_140ADC7A0 tError = pThis->tFile.ReadAt(nPagesSize, pThis->pTables, nTablesSize, &nRead);
    if (tError.nCode != 0 || nRead != nTablesSize)
    {
        char szMessage[0x100];
        ErrorText_140ADC7A0(szMessage, sizeof(szMessage), tError);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to read CDN Index tables. Error (%u): %s", tError.nCode, szMessage);
        return 1;
    }
    return sub_0000000140ADD890(pThis, nTablesSize);
}

// Opens a CDN index for reading; it is closed again when anything is wrong with it.
// 0x0000000140ADC7A0
unsigned char sub_0000000140ADC7A0(IndexFile_140ADC7A0* pThis, const char* szDirectory, const Key_140ADC7A0* pKey)
{
    sub_0000000140ADD400(pThis);
    pThis->tKey = *pKey;
    const unsigned char nResult = Load_140ADC7A0(pThis, szDirectory);
    if (nResult != 0)
        sub_0000000140ADD400(pThis);
    return nResult;
}
