// Character classes (0x40 space, 0x80 digit), a lower-case table and hex digit values.
extern const unsigned short g_0000000141CF8320[256];   // 0x0000000141CF8320
extern const unsigned char g_0000000141CF8620[256];    // 0x0000000141CF8620
extern const signed char g_0000000141E0CD90[256];      // 0x0000000141E0CD90

// Reads an optionally negative decimal, 0x hex or 0b binary integer between surrounding spaces; returns where
// it stopped, or 0 when there is no number.
// 0x0000000140783630
const char* sub_0000000140783630(const char* pText, const char* pEnd, int* pValue)
{
    bool bNegative = false;
    while (pText < pEnd)
    {
        if (!(g_0000000141CF8320[(unsigned char)*pText] & 0x40))
        {
            if (*pText == '-')
            {
                ++pText;
                bNegative = true;
                if (pText >= pEnd)
                    return 0;
            }
            char c = *pText;
            if (!(g_0000000141CF8320[(unsigned char)c] & 0x80))
                return 0;
            int nValue = 0;
            unsigned char cPrefix = 0;
            if (c == '0' && pText + 1 < pEnd && pText[1])
                cPrefix = g_0000000141CF8620[(unsigned char)pText[1]];
            if (cPrefix == 'x')
            {
                pText += 2;
                if (pText >= pEnd)
                    return 0;
                do
                {
                    int nDigit = g_0000000141E0CD90[(unsigned char)*pText];
                    if ((unsigned int)nDigit > 15)
                        break;
                    nValue = nValue * 16 + nDigit;
                    ++pText;
                } while (pText < pEnd);
            }
            else if (cPrefix == 'b')
            {
                pText += 2;
                if (pText >= pEnd)
                    return 0;
                do
                {
                    int nDigit = *pText - '0';
                    if ((unsigned int)nDigit > 1)
                        break;
                    nValue = nValue * 2 + nDigit;
                    ++pText;
                } while (pText < pEnd);
            }
            else
            {
                do
                {
                    nValue = nValue * 10 + *pText - '0';
                    ++pText;
                } while (pText < pEnd && (g_0000000141CF8320[(unsigned char)*pText] & 0x80));
            }
            *pValue = bNegative ? -nValue : nValue;
            while (pText < pEnd && (g_0000000141CF8320[(unsigned char)*pText] & 0x40))
                ++pText;
            return pText;
        }
        ++pText;
    }
    return 0;
}
