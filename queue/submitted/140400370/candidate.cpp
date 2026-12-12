struct D2UnknownStrc
{
    char unk0x000[0x118];
    int n118;                               // 0x118
    int n11C;                               // 0x11C
};

// 0x0000000140400370
void sub_0000000140400370(void* pArg1, void* pArg2, void* pArg3, D2UnknownStrc* pData)
{
    pData->n11C = pData->n118;
    pData->n118 = 0;
}
