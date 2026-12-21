struct D2Unk14102A460
{
    float f00;
    float f04;
    float f08;
    int n0C;
    unsigned char n10;
};

// 0x000000014102A460
D2Unk14102A460* sub_000000014102A460(D2Unk14102A460* p1, float f2, float f3)
{
    p1->n0C = -1;
    p1->n10 = 0;
    p1->f04 = f3 * f3;
    p1->f00 = f2 * f2;
    p1->f08 = (f3 * f3) * 1.05f;
    return p1;
}
