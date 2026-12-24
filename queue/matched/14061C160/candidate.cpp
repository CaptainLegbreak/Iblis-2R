inline bool sub_000000014061C160_IsDigit(int nChar)
{
    return nChar >= '0' && nChar <= '9';
}

// 0x000000014061C160
bool sub_000000014061C160(void* pThis, const int& nChar)
{
    return sub_000000014061C160_IsDigit(nChar);
}
