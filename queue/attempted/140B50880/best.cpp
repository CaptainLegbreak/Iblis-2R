unsigned long long sub_0000000140BC6160(void* pOut, unsigned long long nOutSize, const char* pText, unsigned long long nLength);   // 0x0000000140BC6160

inline bool IsSpace_140B50880(char c)
{
    return c == ' ' || (unsigned char)(c - '\t') <= 4;
}

// Reads 32 hex digits into 16 bytes after optional white space; how many characters that took, or 0 on failure.
inline unsigned long long ParseHex16_140B50880(const char* pText, unsigned long long nLength, unsigned char* pOut)
{
    for (int i = 0; i < 16; ++i)
        pOut[i] = 0;
    const char* pEnd = pText + nLength;
    const char* pDigits = pText;
    while (pDigits != pEnd && IsSpace_140B50880(*pDigits))
        ++pDigits;
    unsigned long long nSkipped = pDigits - pText;
    if (sub_0000000140BC6160(pOut, 16, pDigits, nLength - nSkipped) == 16)
        return nSkipped + 32;
    return 0;
}

// Reads 16 bytes written as 32 hex digits after optional white space; false only when the text ends first. The cursor
// moves past the digits only when all 16 bytes were read.
// 0x0000000140B50880
bool sub_0000000140B50880(const char** ppCursor, const char* pEnd, unsigned char* pOut)
{
    while (*ppCursor < pEnd && IsSpace_140B50880(**ppCursor))
        ++*ppCursor;
    const char* pText = *ppCursor;
    if (pText >= pEnd)
        return false;
    *ppCursor += ParseHex16_140B50880(pText, pEnd - pText, pOut);
    return true;
}
