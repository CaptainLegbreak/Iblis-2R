// Fog save container (D2R-only): stores the int it is given at +0x37C.

struct sub_00000001409F8440_SaveContainer
{
    char _unk0x000[0x37C];
    int nField37C;                                   // +0x37C
};

// 0x00000001409F8440
void sub_00000001409F8440(sub_00000001409F8440_SaveContainer* pContainer, int nValue)
{
    pContainer->nField37C = nValue;
}
