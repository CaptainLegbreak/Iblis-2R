// The Debug build's source for this function (Iblis-2R-Debug 0x143FEDFB0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_143FEDFB0;
struct Object_143FEDFB0_1;
struct Object_143FEDFB0_1
{
    char _unk0x00[0x178];
    unsigned char n178;                     // 0x178
};
struct Object_143FEDFB0
{
    int n00;                                // 0x00
    unsigned char n04;                      // 0x04
    unsigned char n05;                      // 0x05
    unsigned char n06;                      // 0x06
};

extern int g_0000000141C814A4;   // 0x0000000141C814A4
void sub_0000000140CB1860();   // 0x0000000140CB1860
static __forceinline void Call_sub_0000000140CB1860(void* a0) { sub_0000000140CB1860(); }

// 0x0000000140CB1A50
void sub_0000000140CB1A50(Object_143FEDFB0_1* pArg1, Object_143FEDFB0* pArg2)
{
    if (!pArg2->n06)
    {
        if (pArg2->n00 == 1)
        {
            if (pArg2->n04 || pArg2->n05)
            {
                if (g_0000000141C814A4 == 1 && !pArg2->n04)
                    g_0000000141C814A4 = 0;
                Call_sub_0000000140CB1860(pArg1);
            }
            pArg1->n178 = 0;
        }
        return;
    }
    pArg1->n178 = 0;
}
