int sub_0000000141434710(int nValue, int nIndex);   // 0x0000000141434710
bool sub_0000000141434280(int nValue);   // 0x0000000141434280

// 0x0000000140AE1EC0
bool sub_0000000140AE1EC0(void* pThis, int nValue)
{
    if ((sub_0000000141434710(nValue, 1) >> 8) & 1)
        return true;
    return sub_0000000141434280(nValue);
}
