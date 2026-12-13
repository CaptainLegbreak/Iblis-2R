// 0x00000001411285E0
bool sub_00000001411285E0(unsigned int nChar, unsigned int nMin, unsigned int nMax)
{
    if (nChar - 0xD800 <= 0x7FF)
        return false;
    return nChar >= nMin && nChar <= nMax;
}
