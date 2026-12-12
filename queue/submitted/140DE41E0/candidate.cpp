struct D2UnknownStrc
{
    char unk0x000[0x258];
    void* p258;                             // 0x258
};

// 0x0000000140DE41E0
int sub_0000000140DE41E0(D2UnknownStrc* pThis, void** ppOut)
{
    if (!ppOut)
        return 0x25;
    *ppOut = pThis->p258;
    return 0;
}
