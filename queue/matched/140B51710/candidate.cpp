#include <string.h>

extern "C" unsigned long __cdecl _exception_code();

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BCEFA0(char* pBuffer, unsigned long long nSize, unsigned int nError);   // 0x0000000140BCEFA0

// An operating-system error code.
struct SystemError_140B51710
{
    unsigned int nCode;
};

// Copies a literal's characters, then terminates.
template <unsigned long long N> inline void CopyLiteral_140B51710(char* pDest, const char (&szText)[N])
{
    memcpy(pDest, szText, N - 1);
    pDest[N - 1] = 0;
}

// The system's text for an error code; a few common codes have fixed texts.
inline void ErrorText_140B51710(char* szMessage, unsigned long long nSize, const SystemError_140B51710& tError)
{
    if (tError.nCode == 0)
        CopyLiteral_140B51710(szMessage, "Success");
    else if (tError.nCode == 122)
        CopyLiteral_140B51710(szMessage, "Result too large");
    else if (tError.nCode == 87)
        CopyLiteral_140B51710(szMessage, "Invalid argument");
    else if (tError.nCode == 1)
        CopyLiteral_140B51710(szMessage, "Operation not supported");
    else
        sub_0000000140BCEFA0(szMessage, nSize, tError.nCode);
}

struct BCPack_140B51710
{
    void* pfUnknown;                    // 0x00
    long (*pfCompress)(unsigned long long* pPackedSize, unsigned long long* pWorkSize, void* pTarget, const void* pSource, unsigned long long nSourceSize, int nFormat, int nFlags);   // 0x08
    long (*pfDecompress)(void* pTarget, const void* pSource, unsigned long long nSourceSize, unsigned long long nSize, unsigned long long nTargetSize, int nFormat);   // 0x10
};

// Compresses a stream with BCPack and stores the packed size; the result is the library's error code.
// 0x0000000140B51710
unsigned char sub_0000000140B51710(BCPack_140B51710* pLibrary, void* pTarget, unsigned int nTargetSize, const void* pSource, unsigned int nSourceSize, unsigned int nEncoding, unsigned int* pPackedSize)
{
    if (!pLibrary->pfUnknown)
        return 5;
    if (nTargetSize < nSourceSize)
        return 4;
    unsigned long long nPackedSize = 0;
    unsigned long long nWorkSize = 0;
    int nFormat;
    switch (nEncoding)
    {
    case 1: nFormat = 70; break;
    case 2: nFormat = 73; break;
    case 3: nFormat = 76; break;
    case 4: nFormat = 79; break;
    case 5: nFormat = 82; break;
    case 6: nFormat = 94; break;
    case 7: nFormat = 97; break;
    default:
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Cannot compress BCPack data. Invalid BCn encoding type specified: %u", nEncoding);
        return 3;
    }
    unsigned long nException = 0;
    long nResult;
    __try
    {
        nResult = pLibrary->pfCompress(&nPackedSize, &nWorkSize, pTarget, pSource, nSourceSize, nFormat, 1);
    }
    __except ((nException = _exception_code(), 1))
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to compress data stream using BCPack. Got exception code: %u", nException);
        return 8;
    }
    if (nResult == (long)0x80004005)
        return 4;
    if (nResult < 0)
    {
        char szMessage[0x100];
        sub_0000000140BCEFA0(szMessage, sizeof(szMessage), nResult);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to compress data stream using BCPack. Error (%d): %s", nResult, szMessage);
        return 1;
    }
    *pPackedSize = (unsigned int)nPackedSize;
    return 0;
}
