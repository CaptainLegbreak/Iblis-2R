struct D2Local_140D58200;

struct D2UnknownOwnerStrc
{
    char unk0x0000[0x95B8];
    D2Local_140D58200* pSpecial;                // 0x95B8
};

struct D2Local_140D58200
{
    char unk0x00[0x28];
    D2UnknownOwnerStrc* pOwner;             // 0x28
};

void sub_0000000140D95480(D2Local_140D58200* pThis, int nFlags);   // 0x0000000140D95480

// 0x0000000140D58200
void sub_0000000140D58200(D2Local_140D58200* pThis)
{
    if (pThis && pThis != pThis->pOwner->pSpecial)
        sub_0000000140D95480(pThis, 0);
}
