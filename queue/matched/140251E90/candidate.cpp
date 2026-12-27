// The Debug build's source for this function (Iblis-2R-Debug 0x140A0AB70) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cmath>
struct Object_140A0AB70;
struct Object_140A0AB70
{
    char _unk0x00[0x8];
    float f08;                              // 0x08
    int n0C;                                // 0x0C
    char _unk0x10[0x10];
    float f20;                              // 0x20
    float f24;                              // 0x24
    float f28;                              // 0x28
    int n2C;                                // 0x2C
    char _unk0x30[0x4];
    int n34;                                // 0x34
};

// 0x0000000140251E90
void ENVIRONMENT_UpdateLightIntensity(Object_140A0AB70* pArg1, int nArg2, int nArg3)
{
    if (nArg3 == 3)
    {
        int nLocal1 = 16;
        switch (nArg2)
        {
        case 103:
            nLocal1 = 128;
            break;
        case 104:
            nLocal1 = 64;
            break;
        case 105:
            nLocal1 = 56;
            break;
        case 106:
            nLocal1 = 48;
        }
        if (pArg1->n0C < nLocal1)
            ++pArg1->n0C;
        if (pArg1->n0C > nLocal1)
            --pArg1->n0C;
        if (pArg1->n0C == 0)
            pArg1->n0C = nLocal1;
        return;
    }
    if (pArg1->n34 == 0)
    {
        if (nArg2 == 120 || nArg2 == 137)
        {
            pArg1->n0C = 200;
            return;
        }
        double dLocal2 = (double)pArg1->f08 / (double)pArg1->n2C / 180.0 * 3.1415927410125732;
        if ((float)(pArg1->n2C * 180) > pArg1->f08)
        {
            pArg1->f20 = (float)(-cos(dLocal2));
            pArg1->f28 = (float)sin(dLocal2);
        }
        else
        {
            pArg1->f20 = (float)(-cos(dLocal2));
            pArg1->f28 = (float)(sin(dLocal2) / 2.0);
        }
        pArg1->f24 = 0.0f;
        double dLocal3 = (double)(pArg1->f28 * 128.0f + 128.0f);
        pArg1->n0C = (int)(dLocal3 + 0.5);
        int nLocal4 = 0;
        int nLocal5 = 255;
        if (nArg3 == 4)
            nLocal5 = 170;
        pArg1->n0C = (pArg1->n0C > nLocal4 ? pArg1->n0C : nLocal4) < nLocal5 ? pArg1->n0C > nLocal4 ? pArg1->n0C : nLocal4 : nLocal5;
        return;
    }
    if (pArg1->n0C > 32)
        pArg1->n0C -= 8;
    if (pArg1->n0C < 32)
        pArg1->n0C = 32;
}
