struct Clock_140152B90
{
    char aUnk00[0x08];
    int nTick;                              // 0x08
};

extern Clock_140152B90* g_0000000141E11688;   // 0x0000000141E11688
// iblis: differs only the tick counter at +0x8 is read here
extern int g_0000000141EDA44C;   // 0x0000000141EDA44C
extern int g_0000000141EDA024;   // 0x0000000141EDA024
extern int g_0000000141EDA020;   // 0x0000000141EDA020
extern int g_0000000141EDA02C;   // 0x0000000141EDA02C
extern int g_0000000141ED9FF4;   // 0x0000000141ED9FF4

void* sub_00000001400A94A0();   // 0x00000001400A94A0
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40

// When sub_0000000140823E40 accepts the object from sub_00000001400A94A0 and nValue is nonzero, records the four
// values and the current tick in globals.
// 0x0000000140152B90
void sub_0000000140152B90(int nFirst, int nSecond, int nValue, int nFourth)
{
    if (sub_0000000140823E40(sub_00000001400A94A0()) && nValue)
    {
        g_0000000141EDA44C = nSecond;
        g_0000000141EDA024 = nValue;
        g_0000000141EDA020 = nFourth;
        g_0000000141EDA02C = g_0000000141E11688->nTick;
        g_0000000141ED9FF4 = nFirst;
    }
}
