// Writes the system's text for an error code into a buffer as UTF-8 without the trailing ".\r\n"; unknown codes
// become "Unknown Error: " and the number. Returns the length of the text.

#include <malloc.h>

extern "C" __declspec(dllimport) unsigned long __stdcall FormatMessageW(unsigned long dwFlags, const void* lpSource, unsigned long dwMessageId,
                                                                        unsigned long dwLanguageId, wchar_t* lpBuffer, unsigned long nSize,
                                                                        void* Arguments);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr,
                                                                   int cchWideChar, char* lpMultiByteStr, int cbMultiByte,
                                                                   const char* lpDefaultChar, int* lpUsedDefaultChar);

unsigned long long sub_0000000140AC9A80(char* pDest, unsigned long long nSize, const char* pSource);   // 0x0000000140AC9A80
unsigned long long sub_0000000140B50430(char* pBuffer, unsigned long long nBufferSize, int nValue);   // 0x0000000140B50430

// Writes a number and returns its length; the text is cut to nothing when it doesn't fit.
inline unsigned long long AppendValue(char* pBuffer, unsigned long long nSize, const int& nValue)
{
    const unsigned long long nLength = sub_0000000140B50430(pBuffer, nSize, nValue);
    if (nSize)
        pBuffer[nLength < nSize ? nLength : 0] = '\0';
    return nLength;
}

inline unsigned long long AppendEnd(char* pBuffer, unsigned long long nSize)
{
    if (nSize)
        pBuffer[0] = '\0';
    return 0;
}

inline unsigned long long AppendRest(char* pBuffer, unsigned long long nSize, const int& nValue)
{
    const unsigned long long nLength = AppendValue(pBuffer, nSize, nValue);
    if (nLength < nSize)
    {
        pBuffer += nLength;
        nSize -= nLength;
    }
    else
        nSize = 0;
    return nLength + AppendEnd(pBuffer, nSize);
}

// Writes a text and a number one after the other into a buffer that the caller names by reference.
inline unsigned long long MultiToString(char* const& pBuffer, unsigned long long nSize, const char* szText, const int& nValue)
{
    char* pOut = pBuffer;
    const unsigned long long nLength = sub_0000000140AC9A80(pOut, nSize, szText);
    if (nLength < nSize)
    {
        pOut += nLength;
        nSize -= nLength;
    }
    else
        nSize = 0;
    return nLength + AppendRest(pOut, nSize, nValue);
}

// 0x0000000140B543B0
unsigned long long sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, int nError)
{
    wchar_t* pWide = (wchar_t*)_alloca(nSize * sizeof(wchar_t));
    unsigned long nLength = FormatMessageW(0x1200, nullptr, nError, 0, pWide, (unsigned long)nSize, nullptr);
    if (!nLength)
    {
        return MultiToString(pBuffer, nSize, "Unknown Error: ", nError);
    }

    if (nLength >= 3 && pWide[nLength - 3] == L'.')
    {
        nLength -= 3;
        pWide[nLength] = L'\0';
    }
    unsigned long long nWritten = WideCharToMultiByte(0xFDE9, 0, pWide, nLength, pBuffer, (int)nSize, nullptr, nullptr);
    if (nSize)
        pBuffer[nWritten >= nSize ? nSize - 1 : nWritten] = '\0';
    return nWritten;
}
