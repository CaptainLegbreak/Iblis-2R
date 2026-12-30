extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320
extern signed char g_0000000141E0CD90[256];      // 0x0000000141E0CD90
struct TextView_1407A6800
{
    const char* pText;                      // 0x00
    unsigned int nLength;                   // 0x08

    __forceinline TextView_1407A6800() : pText(nullptr), nLength(0) {}
};
__declspec(noalias) unsigned int sub_00000001407A6930(const char* pText, unsigned int nLength, unsigned int nType, TextView_1407A6800* pView, unsigned int* pFlags);   // 0x00000001407A6930

// Tells whether a character may start a word.
__forceinline bool Starts_14079D7E0(unsigned char c)
{
    if (g_0000000141CF8320[c] & 0x880)
        return true;
    return c == '#' || c == '$' || c == '%' || c == '\'' || c == '*' || c == '+' || c == '.' || c == '/' || c == ':'
        || c == '<' || c == '>' || c == '?' || c == 0x40 || c == '[' || c == '\\' || c == ']' || c == '^' || c == '~';
}
// The end of the word that starts at nStart.
__forceinline unsigned int End_14079D7E0(const char* pText, unsigned int nLength, unsigned int nStart, char cFirst)
{
    unsigned int i = nStart;
    if (cFirst == '"')
    {
        ++i;
        if (i < nLength)
        {
            unsigned int nMore = i + 2;   // where the character after the next one is
            do
            {
                const char c = pText[i];
                ++i;
                if (c == '"')
                    break;
                ++nMore;
                if (c == '\\' && nMore < nLength)
                {
                    const unsigned short w = *reinterpret_cast<const unsigned short*>(pText + i);
                    if (w == 0x0A0D || w == 0x0D0A)
                    {
                        ++i;
                        ++nMore;
                    }
                    ++i;
                    ++nMore;
                }
            }
            while (i < nLength);
        }
    }
    else
    {
        while (i < nLength && (g_0000000141CF8320[static_cast<unsigned char>(pText[i])] & 0x3010) == 0x10 && pText[i] != '{' && pText[i] != '"')
            ++i;
    }
    return i;
}
// Reads hexadecimal digits up to pEnd; the place after them, or null when there are none.
__forceinline const char* Hex_14079D7E0(const char* p, const char* pEnd, unsigned int& nValue)
{
    nValue = 0;
    if (p >= pEnd)
        return nullptr;
    do
    {
        const int nDigit = g_0000000141E0CD90[static_cast<unsigned char>(*p)];
        if (static_cast<unsigned int>(nDigit) > 15)
            break;
        nValue <<= 4;
        ++p;
        nValue += nDigit;
    }
    while (p < pEnd);
    return p;
}
// Reads a hash, a dollar sign with eight digits, at *pAt and moves *pAt behind the word; 0 when there is none.
// 0x000000014079D7E0
unsigned int sub_000000014079D7E0(const char* pText, unsigned int nLength, unsigned int* pAt, unsigned int* pFlags)
{
    TextView_1407A6800 tWord;
    unsigned long long nStart = *pAt;
    const char* const p = pText + nStart;
    const char c = *p;
    if (!Starts_14079D7E0(c) && c != '"')
        return 0;
    const unsigned int nEnd = End_14079D7E0(pText, nLength, nStart, c);
    if (sub_00000001407A6930(p, nEnd - nStart, nStart, &tWord, pFlags) == 0)
        return 0;
    *pAt = nEnd;
    if (tWord.nLength != 9 || *tWord.pText != '$')
        return 0;
    unsigned int nValue;
    const char* const pDigits = tWord.pText + 1;
    if (Hex_14079D7E0(pDigits, pDigits + 8, nValue) != pDigits + 8)
        return 0;
    return nValue;
}
