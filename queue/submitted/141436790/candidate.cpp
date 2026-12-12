extern "C" unsigned long long strlen(const char* szText);

// True when the text is exactly three ASCII letters; a negative length means it is zero-terminated.
// 0x0000000141436790
bool sub_0000000141436790(const char* szText, int nLength)
{
    if (nLength < 0)
    {
        nLength = static_cast<int>(strlen(szText));
    }
    if (nLength != 3)
        return false;
    for (long long i = 0; i < 3; ++i)
    {
        const char c = szText[i];
        if (!((unsigned char)(c - 'a') <= 25 || (unsigned char)(c - 'A') <= 25))
            return false;
    }
    return true;
}
