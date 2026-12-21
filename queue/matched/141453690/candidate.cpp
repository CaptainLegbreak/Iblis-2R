struct D2UnknownResultStrc
{
    char unk0x000[0x1F0];
    void* p1F0;                             // 0x1F0
};

struct D2UnknownStrc
{
    char unk0x00[0x38];
    char pEntries[8];                         // 0x38
};

D2UnknownResultStrc* sub_00000001414585C0(void* pData);   // 0x00000001414585C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000141453690
void* sub_0000000141453690(D2UnknownStrc* pThis)
{
    return sub_00000001414585C0(pThis->pEntries)->p1F0;
}
