// Frees a wide string's heap buffer when it has one and resets it to the empty in-place state.
void sub_0000000140752EC0(void* pMemory, unsigned long long nSize);   // 0x0000000140752EC0

struct WideString_1412A84F0
{
    union
    {
        wchar_t* pData;
        wchar_t aBuffer[8];
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x00000001412A84F0
void sub_00000001412A84F0(WideString_1412A84F0* pString)
{
    if (pString->nCapacity >= 8)
        sub_0000000140752EC0(pString->pData, pString->nCapacity * 2 + 2);
    pString->nCapacity = 7;
    pString->nSize = 0;
    pString->aBuffer[0] = 0;
}
