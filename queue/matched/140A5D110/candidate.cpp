const wchar_t* sub_0000000140A5CFC0(const wchar_t* pszText, int nLength, const wchar_t* pszFind);   // 0x0000000140A5CFC0

// 0x0000000140A5D110
const wchar_t* sub_0000000140A5D110(const wchar_t* pszText, wchar_t wChar, int nLength)
{
    if (nLength <= 0)
        return nullptr;

    if ((wChar & 0xFFFFF800) == 0xD800)
        return sub_0000000140A5CFC0(pszText, nLength, &wChar);

    const wchar_t* pEnd = pszText + nLength;
    do
    {
        --pEnd;
        if (*pEnd == wChar)
            return pEnd;
    } while (pszText != pEnd);
    return nullptr;
}
