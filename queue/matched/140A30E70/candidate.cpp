struct D2UnknownChildStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

struct D2UnknownArgStrc
{
    char unk0x00[0x60];
    D2UnknownChildStrc* pChild;             // 0x60
};

struct D2UnknownStrc
{
    char unk0x00[0x38];
    void* pEntries;                              // 0x38
};

void sub_0000000140A1EA30(void* pOwner, D2UnknownChildStrc* pChild);   // 0x0000000140A1EA30
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140A30E70
void sub_0000000140A30E70(D2UnknownStrc* pThis, D2UnknownArgStrc* pArg)
{
    D2UnknownChildStrc* pChild = pArg->pChild;
    if (pChild && pChild->p8)
        sub_0000000140A1EA30(pThis->pEntries, pChild);
}
