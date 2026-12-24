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

static inline unsigned long long AppendInt_140B543B0(char* pBuffer, unsigned long long nSize, int nValue)
{
    unsigned long long nLength = sub_0000000140B50430(pBuffer, nSize, nValue);
    if (nSize)
        pBuffer[nLength < nSize ? nLength : 0] = '\0';
    return nLength;
}

template <typename T> static inline const T& Min_140B543B0(const T& a, const T& b)
{
    return b < a ? b : a;
}

// 0x0000000140B543B0
unsigned long long sub_0000000140B543B0(char* pBuffer, unsigned long long nSize, unsigned long nError)
{
    wchar_t* pWide = (wchar_t*)_alloca(nSize * sizeof(wchar_t));
    unsigned long nLength = FormatMessageW(0x1200, nullptr, nError, 0, pWide, (unsigned long)nSize, nullptr);
    if (!nLength)
    {
        unsigned long long nPrefix = sub_0000000140AC9A80(pBuffer, nSize, "Unknown Error: ");
        if (nPrefix < nSize)
        {
            pBuffer += nPrefix;
            nSize -= nPrefix;
        }
        else
        {
            nSize = 0;
        }
        unsigned long long nNumber = AppendInt_140B543B0(pBuffer, nSize, nError);
        if (nNumber < nSize)
            pBuffer[nNumber] = '\0';
        return nNumber + nPrefix;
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
