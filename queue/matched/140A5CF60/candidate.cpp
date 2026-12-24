const wchar_t* sub_0000000140A5CBB0(const wchar_t* pText, int nLength, const wchar_t* pNeedle, int nNeedleLength);   // 0x0000000140A5CBB0

// Finds a UTF-16 code unit; a surrogate is searched for as a one-unit string.
// 0x0000000140A5CF60
const wchar_t* sub_0000000140A5CF60(const wchar_t* pText, wchar_t cChar, int nLength)
{
    if (nLength <= 0)
        return nullptr;
    if (((unsigned int)cChar & 0xFFFFF800) == 0xD800)
        return sub_0000000140A5CBB0(pText, nLength, &cChar, 1);
    const wchar_t* pEnd = pText + nLength;
    do
    {
        if (*pText == cChar)
            return pText;
        ++pText;
    } while (pText != pEnd);
    return nullptr;
}
