// Frees a wide string's heap buffer when it has one and resets it to the empty in-place state.
void sub_00000001407C3A90(void* pMemory, unsigned long long nSize);   // 0x00000001407C3A90

struct WideString_14132EAA0
{
    union
    {
        wchar_t* pData;
        wchar_t aBuffer[8];
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// 0x000000014132EAA0
void sub_000000014132EAA0(WideString_14132EAA0* pString)
{
    if (pString->nCapacity >= 8)
        sub_00000001407C3A90(pString->pData, pString->nCapacity * 2 + 2);
    pString->nCapacity = 7;
    pString->nSize = 0;
    pString->aBuffer[0] = 0;
}
