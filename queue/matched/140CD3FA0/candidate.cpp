struct D2Local_140CD3FA0;

struct D2UnknownOwnerStrc
{
    char unk0x0000[0x95B8];
    D2Local_140CD3FA0* pSpecial;                // 0x95B8
};

struct D2Local_140CD3FA0
{
    char unk0x00[0x28];
    D2UnknownOwnerStrc* pOwner;             // 0x28
};

void sub_0000000140D111B0(D2Local_140CD3FA0* pThis, int nFlags);   // 0x0000000140D111B0

// 0x0000000140CD3FA0
void sub_0000000140CD3FA0(D2Local_140CD3FA0* pThis)
{
    if (pThis && pThis != pThis->pOwner->pSpecial)
        sub_0000000140D111B0(pThis, 0);
}
