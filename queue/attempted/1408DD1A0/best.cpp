struct D2UnknownEntryStrc
{
    char data[0xB0];
};

struct D2UnknownStrc
{
    void* p0;                               // 0x00
    D2UnknownEntryStrc* pEntries;           // 0x08
    unsigned int nIndex;                    // 0x10
};

void sub_0000000140980790(D2UnknownEntryStrc* pEntry, void* pArg, unsigned char nMode);   // 0x0000000140980790

// 0x00000001408DD1A0
void sub_00000001408DD1A0(D2UnknownStrc* pThis, void* pArg)
{
    sub_0000000140980790(&pThis->pEntries[pThis->nIndex], pArg, 9);
}
