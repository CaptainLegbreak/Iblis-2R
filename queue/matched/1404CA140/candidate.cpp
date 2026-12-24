// Forwards the referenced pointer and value to sub_00000001404C5100.
void sub_00000001404C5100(void* pValue, int nValue);   // 0x00000001404C5100

// 0x00000001404CA140
void sub_00000001404CA140(void* pUnused, const int& nValue, void* const& pValue)
{
    return sub_00000001404C5100(pValue, nValue);
}
