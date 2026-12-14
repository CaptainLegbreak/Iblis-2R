// Classifies a double: 1 = +infinity, 2 = -infinity, 3 = quiet NaN, 4 = signalling NaN, 0 = anything else.
#define D_EXP(x) (*((unsigned short*)&(x) + 3))
#define D_HI(x) (*((unsigned int*)&(x) + 1))
#define D_LO(x) (*((unsigned int*)&(x)))

// 0x000000014159FB34
int sub_000000014159FB34(double dValue)
{
    if (D_HI(dValue) == 0x7ff00000 && D_LO(dValue) == 0)
        return 1;
    if (D_HI(dValue) == 0xfff00000 && D_LO(dValue) == 0)
        return 2;
    if ((D_EXP(dValue) & 0x7ff8) == 0x7ff8)
        return 3;
    if ((D_EXP(dValue) & 0x7ff8) == 0x7ff0 && (D_HI(dValue) << 13 || D_LO(dValue)))
        return 4;
    return 0;
}
