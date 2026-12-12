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

// 0x00000001409DB760
int sub_00000001409DB760(D2UnknownStrc* pThis)
{
    pThis->p18 = pThis->pOwner->p3A8 + 0x2CC;
    return 0;
}
