#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B56B00
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B56B00(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B56B00(char* szMessage, unsigned long long nSize, const SystemError_140B56B00& tError)
{
    if (tError.nCode == 0)
    {
        CopyLiteral_140B56B00(szMessage, "Success");
        return;
    }
    if (tError.nCode == 122)
    {
        CopyLiteral_140B56B00(szMessage, "Result too large");
        return;
    }
    if (tError.nCode == 87)
    {
        CopyLiteral_140B56B00(szMessage, "Invalid argument");
        return;
    }
    if (tError.nCode == 1)
    {
        CopyLiteral_140B56B00(szMessage, "Operation not supported");
        return;
    }
    sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* pBuffer, unsigned int nBytesToWrite, unsigned int* pBytesWritten, void* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

extern const int g_000000014165C98C;   // 0x000000014165C98C
// iblis: differs the error code is a small struct: only that keeps it in ebx beside the bytes written

struct File_140B56B00
{
    void* hFile;

    // Writes at the current position; the number of bytes written comes back through pWritten.
    SystemError_140B56B00 Write(const void* pData, unsigned int nSize, unsigned int* pWritten) const
    {
        unsigned int nWritten;
        if (!WriteFile(hFile, pData, nSize, &nWritten, nullptr))
        {
            *pWritten = 0;
            const SystemError_140B56B00 tError = { GetLastError() };
            return tError;
        }
        *pWritten = nWritten;
        return (*(const SystemError_140B56B00*)&g_000000014165C98C);
    }
};

struct AllocatorHooks_140B56B00
{
    void* pVtbl;                        // 0x00
    void* (*pfAlloc)(void* pContext, void* pUnknown, unsigned long long nSize, unsigned int nAlignment, bool bThrow, const char* szFile, int nLine);   // 0x08
    void* pContext;                     // 0x10
};
AllocatorHooks_140B56B00* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
// iblis: differs the definition names its own type for the same three fields

struct Key_140B56B00
{
    unsigned char aBytes[16];
};

struct Footer_140B56B00
{
    unsigned char a00[7];               // 0x18
    unsigned char nDigestSize;          // 0x1F
    unsigned char a08[12];              // 0x20
};

struct IndexFile_140B56B00
{
    Key_140B56B00 tKey;                 // 0x00
    File_140B56B00 tFile;               // 0x10
    Footer_140B56B00 tFooter;           // 0x18
    unsigned int nBlockSize;            // 0x2C
    char pad_0030[8];
    unsigned int nBlocks;               // 0x38
    unsigned int nDigestOffset;         // 0x3C
    unsigned int nTableSize;            // 0x40
    char pad_0044[4];
    void* pTail;                        // 0x48
};
void sub_0000000140B57360(IndexFile_140B56B00* pThis);   // 0x0000000140B57360
// iblis: differs its definition names a partial type for the same object
unsigned char sub_0000000140B57400(IndexFile_140B56B00* pThis, const char* szDirectory, int nMode);   // 0x0000000140B57400
unsigned char sub_0000000140B57610(IndexFile_140B56B00* pThis);   // 0x0000000140B57610
unsigned char sub_0000000140B577F0(IndexFile_140B56B00* pThis, unsigned int nTailSize);   // 0x0000000140B577F0
// iblis: differs its definition names a partial type for the same object
unsigned char sub_0000000140B57930(IndexFile_140B56B00* pThis, const unsigned char* pData);   // 0x0000000140B57930

__forceinline unsigned char Create_140B56B00(IndexFile_140B56B00* pThis, const char* szDirectory, const unsigned char* pData, unsigned int nSize)
{
    if (nSize < sizeof(Footer_140B56B00))
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read CDN Index footer. Expected at least %u bytes, but only got %u", (unsigned int)sizeof(Footer_140B56B00), nSize);
        return 8;
    }
    pThis->tFooter = *(const Footer_140B56B00*)(pData + (nSize - (unsigned int)sizeof(Footer_140B56B00)));
    unsigned char nResult = sub_0000000140B57610(pThis);
    if (nResult != 0)
        return nResult;
    const unsigned int nBlockBytes = pThis->nBlocks * pThis->nBlockSize;
    const unsigned int nTailSize = pThis->tFooter.nDigestSize + pThis->nTableSize + pThis->nDigestOffset;
    const unsigned int nExpected = nBlockBytes + (unsigned int)sizeof(Footer_140B56B00) + nTailSize;
    if (nSize != nExpected)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid CDN Index data size. Expected %u bytes, but got %u.", nExpected, nSize);
        return 8;
    }
    AllocatorHooks_140B56B00* pHooks = sub_0000000140B2F0D0();
    pThis->pTail = pHooks->pfAlloc(pHooks->pContext, nullptr, nTailSize, 16, true, "", 0);
    memcpy(pThis->pTail, pData + nBlockBytes, nTailSize);
    nResult = sub_0000000140B577F0(pThis, nTailSize);
    if (nResult != 0)
        return nResult;
    nResult = sub_0000000140B57930(pThis, pData);
    if (nResult != 0)
        return nResult;
    nResult = sub_0000000140B57400(pThis, szDirectory, 5);
    if (nResult != 0)
        return nResult;
    unsigned int nWritten;
    const SystemError_140B56B00 tError = pThis->tFile.Write(pData, nSize, &nWritten);
    if (tError.nCode != 0 || nWritten != nSize)
    {
        char szMessage[0x100];
        ErrorText_140B56B00(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to write CDN Index. Error (%u): %s", tError.nCode, szMessage);
        return 1;
    }
    return 0;
}

// Checks a CDN index held in memory and writes it to its file; the object is emptied again when anything fails.
// 0x0000000140B56B00
unsigned char sub_0000000140B56B00(IndexFile_140B56B00* pThis, const char* szDirectory, const Key_140B56B00* pKey, const unsigned char* pData, unsigned int nSize)
{
    sub_0000000140B57360(pThis);
    pThis->tKey = *pKey;
    const unsigned char nResult = Create_140B56B00(pThis, szDirectory, pData, nSize);
    if (nResult != 0)
        sub_0000000140B57360(pThis);
    return nResult;
}
