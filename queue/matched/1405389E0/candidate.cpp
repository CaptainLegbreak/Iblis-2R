// Forwards the referenced pointer and value to sub_00000001405339A0.
void sub_00000001405339A0(void* pValue, int nValue);   // 0x00000001405339A0

// 0x00000001405389E0
void sub_00000001405389E0(void* pUnused, const int& nValue, void* const& pValue)
{
    return sub_00000001405339A0(pValue, nValue);
}
