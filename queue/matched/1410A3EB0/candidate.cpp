// 0x00000001410A3EB0
bool sub_00000001410A3EB0(unsigned int nChar, unsigned int nMin, unsigned int nMax)
{
    if (nChar - 0xD800 <= 0x7FF)
        return false;
    return nChar >= nMin && nChar <= nMax;
}
