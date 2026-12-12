struct D2UnknownStrc
{
    char unk0x00[0x38];
    void** ppEntries;                       // 0x38
};

// 0x0000000140538A10
void sub_0000000140538A10(D2UnknownStrc* pThis, long long nFirst, long long nSecond)
{
    void** ppEntries = pThis->ppEntries;
    void* pTemp = ppEntries[nSecond];
    ppEntries[nSecond] = ppEntries[nFirst];
    ppEntries[nFirst] = pTemp;
}
