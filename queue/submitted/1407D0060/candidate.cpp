struct D2UnkRecord1407D0060
{
    char pad00[0xC];
    int n0C;
    int n10;
    char pad14[4];
    int n18;
    int n1C;
    char pad20[4];
    float f24;
};

// 0x00000001407D0060
void sub_00000001407D0060(D2UnkRecord1407D0060* pThis)
{
    pThis->n0C = pThis->n18;
    pThis->n10 = pThis->n1C;
    pThis->f24 = -1.0f;
}
