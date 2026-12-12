struct D2UnknownStrc
{
    char unk0x000[0x170];
    int n170;                               // 0x170
};

void sub_00000001402551C0(void* pTarget, int nValue, float fScale);   // 0x00000001402551C0

// 0x000000014031D970
void sub_000000014031D970(D2UnknownStrc* pThis, void* pTarget)
{
    sub_00000001402551C0(pTarget, pThis->n170, 1.0f);
}
