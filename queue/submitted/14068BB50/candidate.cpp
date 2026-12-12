inline bool sub_000000014068BB50_IsDigit(int nChar)
{
    return nChar >= '0' && nChar <= '9';
}

// 0x000000014068BB50
bool sub_000000014068BB50(void* pThis, const int& nChar)
{
    return sub_000000014068BB50_IsDigit(nChar);
}
