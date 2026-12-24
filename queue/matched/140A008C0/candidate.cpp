struct D2UnknownStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
    char unk0x010[0x34 - 0x10];
    int n34;                                // 0x34
    char unk0x038[0x40 - 0x38];
    void* p40;                              // 0x40
};

int sub_0000000140A06E20(void* pArg1, void* pArg2, int nArg3);   // 0x0000000140A06E20

// 0x0000000140A008C0
int sub_0000000140A008C0(D2UnknownStrc* pThis, int nArg)
{
    if (pThis->n34 == -1)
        return 0;
    return sub_0000000140A06E20(pThis->p40, pThis->p8, nArg);
}
