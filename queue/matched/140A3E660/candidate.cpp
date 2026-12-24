struct D2UnknownStrc;

struct D2OwnerStrc
{
    char unk0x00[0x40];
    D2UnknownStrc* p40;                     // 0x40
};

struct D2UnknownStrc
{
    char unk0x00[0x08];
    D2OwnerStrc* pOwner;                    // 0x08
};

// 0x0000000140A3E660
bool sub_0000000140A3E660(D2UnknownStrc* pThis)
{
    D2UnknownStrc* pCurrent = pThis->pOwner->p40;
    return pCurrent == pThis || !pCurrent;
}
