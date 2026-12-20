struct D2UnknownStrc
{
    char unk0x000[0x18];
    bool bInitialized;                      // 0x18
    char unk0x019[3];
    int nValue1C;                             // 0x1C
};

// 0x000000014135A430
int sub_000000014135A430(D2UnknownStrc* pThis)
{
    if (!pThis->bInitialized)
    {
        pThis->nValue1C = 0;
        pThis->bInitialized = true;
        return 0;
    }
    return pThis->nValue1C;
}
