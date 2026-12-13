const wchar_t* sub_0000000140AD6D50(const wchar_t* pszText, int nLength, const wchar_t* pszFind, int nFindLength);   // 0x0000000140AD6D50
// iblis: differs this caller also passes the length of the text to find

// wcsrchr: the last occurrence of a character (a surrogate is searched for as a one-character string).
// 0x0000000140AD6E40
const wchar_t* sub_0000000140AD6E40(const wchar_t* pszText, wchar_t nChar)
{
    if (((unsigned int)nChar & ~0x7FFu) == 0xD800)
    {
        return sub_0000000140AD6D50(pszText, -1, &nChar, 1);
    }
    const wchar_t* pLast = 0;
    for (;;)
    {
        wchar_t nCurrent = *pszText;
        if (nCurrent == nChar)
        {
            pLast = pszText;
        }
        if (!nCurrent)
        {
            break;
        }
        ++pszText;
    }
    return pLast;
}
