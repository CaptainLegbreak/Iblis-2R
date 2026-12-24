struct Clock_140127B10
{
    char aUnk00[0x08];
    int nTick;                              // 0x08
};

extern Clock_140127B10* g_0000000141D22448;   // 0x0000000141D22448
// iblis: differs only the tick counter at +0x8 is read here
extern int g_0000000141DEB1AC;   // 0x0000000141DEB1AC
extern int g_0000000141DEAD84;   // 0x0000000141DEAD84
extern int g_0000000141DEAD80;   // 0x0000000141DEAD80
extern int g_0000000141DEAD8C;   // 0x0000000141DEAD8C
extern int g_0000000141DEAD54;   // 0x0000000141DEAD54

void* sub_00000001400988D0();   // 0x00000001400988D0
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20

// When sub_00000001407B2D20 accepts the object from sub_00000001400988D0 and nValue is nonzero, records the four
// values and the current tick in globals.
// 0x0000000140127B10
void sub_0000000140127B10(int nFirst, int nSecond, int nValue, int nFourth)
{
    if (sub_00000001407B2D20(sub_00000001400988D0()) && nValue)
    {
        g_0000000141DEB1AC = nSecond;
        g_0000000141DEAD84 = nValue;
        g_0000000141DEAD80 = nFourth;
        g_0000000141DEAD8C = g_0000000141D22448->nTick;
        g_0000000141DEAD54 = nFirst;
    }
}
