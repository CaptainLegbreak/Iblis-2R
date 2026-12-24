struct D2Unk140FA6190
{
    float f00;
    float f04;
    float f08;
    int n0C;
    unsigned char n10;
};

// 0x0000000140FA6190
D2Unk140FA6190* sub_0000000140FA6190(D2Unk140FA6190* p1, float f2, float f3)
{
    p1->n0C = -1;
    p1->n10 = 0;
    p1->f04 = f3 * f3;
    p1->f00 = f2 * f2;
    p1->f08 = (f3 * f3) * 1.05f;
    return p1;
}
