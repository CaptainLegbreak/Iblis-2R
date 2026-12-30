// Parses a signed decimal integer at the cursor: skips white space, takes an optional sign, then reads digits in any
// base-36 spelling but stops at the first one that isn't decimal. Overflow gives the largest or the least number. The
// cursor is not moved.
// 0x0000000140B4AAA0
int sub_0000000140B4AAA0(const char** ppText)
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
        int nValue = 0;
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
            if (static_cast<unsigned int>(nDigit) >= 10)
                break;
            const int nOld = nValue;
            nValue = nValue * 10 + nDigit;
            if (nValue < nOld)
                bOverflow = true;
            c = *pText++;
        }
        if (bOverflow)
        {
            const int nWas = nValue;
            nValue = cSign != '-' ? 0x7FFFFFFF : static_cast<int>(0x80000000);
            if (nWas != nValue)
                return nValue;
            bOverflow = false;
        }
    done:
        if (cSign == '-' && !bOverflow)
            nValue = -nValue;
        return nValue;
    }();
}
