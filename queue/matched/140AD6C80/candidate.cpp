const wchar_t* sub_0000000140AD6940(const wchar_t* pText, int nLength, const wchar_t* pNeedle, int nNeedleLength);   // 0x0000000140AD6940

// ICU u_strchr: finds the first occurrence of the code unit; a surrogate goes through the full search so half a pair is never matched.
// 0x0000000140AD6C80
const wchar_t* sub_0000000140AD6C80(const wchar_t* pText, wchar_t c)
{
    if ((c & 0xFFFFF800) == 0xD800)
        return sub_0000000140AD6940(pText, -1, &c, 1);
    for (;;)
    {
        wchar_t cs = *pText;
        if (cs == c)
            return pText;
        if (cs == 0)
            return nullptr;
        ++pText;
    }
}
