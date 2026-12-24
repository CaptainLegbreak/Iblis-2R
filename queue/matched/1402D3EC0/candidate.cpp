struct D2UnknownStrc
{
    char unk0x000[0x170];
    int n170;                               // 0x170
};

void sub_000000014020F380(void* pTarget, int nValue, float fScale);   // 0x000000014020F380

// 0x00000001402D3EC0
void sub_00000001402D3EC0(D2UnknownStrc* pThis, void* pTarget)
{
    sub_000000014020F380(pTarget, pThis->n170, 1.0f);
}
