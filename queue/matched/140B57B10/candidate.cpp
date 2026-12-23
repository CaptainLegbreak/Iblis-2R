#include <string.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B57B10
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B57B10(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B57B10(char* szMessage, unsigned long long nSize, const SystemError_140B57B10& tError)
{
    if (tError.nCode == 0)
        CopyLiteral_140B57B10(szMessage, "Success");
    else if (tError.nCode == 122)
        CopyLiteral_140B57B10(szMessage, "Result too large");
    else if (tError.nCode == 87)
        CopyLiteral_140B57B10(szMessage, "Invalid argument");
    else if (tError.nCode == 1)
        CopyLiteral_140B57B10(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct Overlapped_140B57B10
{
    unsigned long long nInternal;
    unsigned long long nInternalHigh;
    unsigned int nOffset;
    unsigned int nOffsetHigh;
    void* hEvent;
};
extern "C" __declspec(dllimport) int __stdcall ReadFile(void* hFile, void* pBuffer, unsigned int nBytesToRead, unsigned int* pBytesRead, Overlapped_140B57B10* pOverlapped);
extern "C" __declspec(dllimport) unsigned int __stdcall GetLastError();

extern const int g_000000014165C98C;   // 0x000000014165C98C
// iblis: differs the error code is a small struct: only that keeps it in ebx beside the bytes read

// Reads at an offset; reading past the end isn't an error. The number of bytes read comes back through pRead.
inline SystemError_140B57B10 ReadAt_140B57B10(void* hFile, void* pData, unsigned int nSize, unsigned long long nOffset, unsigned int* pRead)
{
    unsigned int nRead;
    Overlapped_140B57B10 tOverlapped = {};
    tOverlapped.nOffset = (unsigned int)nOffset;
    tOverlapped.nOffsetHigh = (unsigned int)(nOffset >> 32);
    if (!ReadFile(hFile, pData, nSize, &nRead, &tOverlapped) && GetLastError() != 38)
    {
        *pRead = 0;
        const SystemError_140B57B10 tError = { GetLastError() };
        return tError;
    }
    *pRead = nRead;
    return (*(const SystemError_140B57B10*)&g_000000014165C98C);
}

struct AllocatorHooks_140B57B10
{
    void* pVtbl;                        // 0x00
    void* (*pfAlloc)(void* pContext, void* pUnknown, unsigned long long nSize, unsigned int nAlignment, bool bThrow, const char* szFile, int nLine);   // 0x08
    void* pContext;                     // 0x10
};
AllocatorHooks_140B57B10* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
// iblis: differs the definition names its own type for the same three fields

struct Digest_140B57B10
{
    unsigned int aWords[4];
};
void sub_0000000140B18EA0(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140B18EA0

inline Digest_140B57B10 DigestOf_140B57B10(const void* pData, unsigned long long nSize)
{
    Digest_140B57B10 tDigest;
    sub_0000000140B18EA0(tDigest.aWords, (const unsigned char*)pData, nSize);
    return tDigest;
}

struct IndexReader_140B57B10
{
    char pad_0000[0x10];
    void* hFile;                        // 0x10
    char pad_0018[7];
    unsigned char nDigestSize;          // 0x1F
    char pad_0020[0x0C];
    unsigned int nBlockSize;            // 0x2C
    char pad_0030[0x0C];
    unsigned int nDigestOffset;         // 0x3C
    char pad_0040[8];
    unsigned char* pTail;               // 0x48
    int nLoadedBlock;                   // 0x50
    char pad_0054[4];
    void* pBlock;                       // 0x58
};

// Loads one block of a CDN index file and checks its digest.
// 0x0000000140B57B10
unsigned char sub_0000000140B57B10(IndexReader_140B57B10* pThis, int nBlock)
{
    if (pThis->nLoadedBlock == nBlock)
        return 0;
    pThis->nLoadedBlock = -1;
    if (!pThis->pBlock)
    {
        const unsigned int nSize = pThis->nBlockSize;
        AllocatorHooks_140B57B10* pHooks = sub_0000000140B2F0D0();
        pThis->pBlock = pHooks->pfAlloc(pHooks->pContext, nullptr, nSize, 16, true, "", 0);
    }
    unsigned int nRead;
    const SystemError_140B57B10 tError = ReadAt_140B57B10(pThis->hFile, pThis->pBlock, pThis->nBlockSize, pThis->nBlockSize * nBlock, &nRead);
    if (tError.nCode != 0 || nRead != pThis->nBlockSize)
    {
        char szMessage[0x100];
        ErrorText_140B57B10(szMessage, sizeof(szMessage), tError);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to read CDN Index block. Error (%u): %s", tError.nCode, szMessage);
        return 1;
    }
    const unsigned char* pExpected = pThis->pTail + pThis->nDigestOffset + pThis->nDigestSize * nBlock;
    const Digest_140B57B10 tDigest = DigestOf_140B57B10(pThis->pBlock, pThis->nBlockSize);
    if (memcmp(pExpected, &tDigest, pThis->nDigestSize) != 0)
        return 8;
    pThis->nLoadedBlock = nBlock;
    return 0;
}
