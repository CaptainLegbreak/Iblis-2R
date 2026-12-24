struct D2OwnerStrc
{
    char unk0x000[0x3A8];
    char* p3A8;                             // 0x3A8
};

struct D2UnknownStrc
{
    D2OwnerStrc* pOwner;                    // 0x00
    char unk0x08[0x18 - 0x08];
    char* p18;                              // 0x18
};

// 0x0000000140968B50
int sub_0000000140968B50(D2UnknownStrc* pThis)
{
    pThis->p18 = pThis->pOwner->p3A8 + 0x2CC;
    return 0;
}
