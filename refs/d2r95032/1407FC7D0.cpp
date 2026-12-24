// Whether two 16-bit texts are equal; a null pointer counts as an empty text.
// 0x00000001407FC7D0
bool sub_00000001407FC7D0(const wchar_t* szFirst, const wchar_t* szSecond)
{
    const bool bFirstEmpty = szFirst == nullptr || *szFirst == 0;
    const bool bSecondEmpty = szSecond == nullptr || *szSecond == 0;
    if (bFirstEmpty || bSecondEmpty)
        return bFirstEmpty == bSecondEmpty;
    unsigned int i = 0;
    while (szFirst[i] != 0 && szSecond[i] != 0)
    {
        if (szFirst[i] != szSecond[i])
            return false;
        ++i;
    }
    return szFirst[i] == szSecond[i];
}
