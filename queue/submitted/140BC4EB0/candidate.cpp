// Parses a decimal integer at the cursor: skips white space, takes an optional sign, then reads digits in any base-36
// spelling but stops at the first one that isn't decimal. Overflow gives -1. The cursor is not moved.
// 0x0000000140BC4EB0
int sub_0000000140BC4EB0(const char** ppText)
{
    const char* pText = *ppText;
    return [&]() -> int
    {
        char c = *pText++;
        char cSign;
    loop:
        cSign = c;
        if (c == ' ' || (unsigned char)(c - 9) <= 4)
        {
            c = *pText++;
            goto loop;
        }
        if (c == '+' || c == '-')
            c = *pText++;
        bool bOverflow = false;
        unsigned int nValue = 0;
        while (true)
        {
            unsigned int nDigit;
            if ((unsigned char)(c - '0') <= 9)
                nDigit = c - '0';
            else if ((unsigned char)(c - 'a') <= 25)
                nDigit = c - 'a' + 10;
            else if ((unsigned char)(c - 'A') <= 25)
                nDigit = c - 'A' + 10;
            else
                break;
            if (nDigit >= 10)
                break;
            if (nValue < 0x19999999 || (nValue == 0x19999999 && nDigit <= 5))
                nValue = nValue * 10 + nDigit;
            else
                bOverflow = true;
            c = *pText++;
        }
        if (bOverflow)
            nValue = 0xFFFFFFFF;
        if (cSign == '-' && !bOverflow)
            nValue = 0 - nValue;
        return nValue;
    }();
}
