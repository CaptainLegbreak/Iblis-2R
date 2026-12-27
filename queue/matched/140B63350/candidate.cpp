// The Debug build's source for this function (Iblis-2R-Debug 0x1438019F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_1438019F0;
struct Object_1438019F0_1;
struct Object_1438019F0_1
{
    unsigned short n00;                     // 0x00
    char _unk0x02[0x2];
};
#pragma pack(push, 1)
struct Object_1438019F0
{
    char _unk0x00[0x10];
    unsigned char* p10;                     // 0x10
    char _unk0x18[0x10];
    unsigned int n28;                       // 0x28
    char _unk0x2C[0x90];
    unsigned char nBC;                      // 0xBC
    char _unk0xBD[0x8F3];
    unsigned char n9B0;                     // 0x9B0
    char _unk0x9B1[0xF5];
    Object_1438019F0_1 atAA6[1];            // 0xAA6
    char _unk0xAAA[0xC66];
    unsigned short n1710;                   // 0x1710
    char _unk0x1712[0x2];
    int n1714;                              // 0x1714
};
#pragma pack(pop)

extern unsigned char g_00000001415C62E8[];   // 0x00000001415C62E8
void sub_0000000140B62E00(void*, void*, int);   // 0x0000000140B62E00

// 0x0000000140B63350
void sub_0000000140B63350(Object_1438019F0* pArg1, int nArg2, int nArg3, int nArg4)
{
    int nLocal1 = 5;
    if (pArg1->n1714 > 16 - nLocal1)
    {
        int nLocal2 = nArg2 - 257;
        pArg1->n1710 |= (unsigned short)nLocal2 << pArg1->n1714;
        pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
        ++pArg1->n28;
        pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
        ++pArg1->n28;
        pArg1->n1710 = (unsigned short)((unsigned short)nLocal2 >> 16 - pArg1->n1714);
        pArg1->n1714 = nLocal1 + pArg1->n1714 - 16;
    }
    else
    {
        pArg1->n1710 |= (unsigned short)(nArg2 - 257) << pArg1->n1714;
        pArg1->n1714 += nLocal1;
    }
    int nLocal3 = 5;
    if (pArg1->n1714 > 16 - nLocal3)
    {
        int nLocal4 = nArg3 - 1;
        pArg1->n1710 |= (unsigned short)nLocal4 << pArg1->n1714;
        pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
        ++pArg1->n28;
        pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
        ++pArg1->n28;
        pArg1->n1710 = (unsigned short)((unsigned short)nLocal4 >> 16 - pArg1->n1714);
        pArg1->n1714 = nLocal3 + pArg1->n1714 - 16;
    }
    else
    {
        pArg1->n1710 |= (unsigned short)(nArg3 - 1) << pArg1->n1714;
        pArg1->n1714 += nLocal3;
    }
    int nLocal5 = 4;
    if (pArg1->n1714 > 16 - nLocal5)
    {
        int nLocal6 = nArg4 - 4;
        pArg1->n1710 |= (unsigned short)nLocal6 << pArg1->n1714;
        pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
        ++pArg1->n28;
        pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
        ++pArg1->n28;
        pArg1->n1710 = (unsigned short)((unsigned short)nLocal6 >> 16 - pArg1->n1714);
        pArg1->n1714 = nLocal5 + pArg1->n1714 - 16;
    }
    else
    {
        pArg1->n1710 |= (unsigned short)(nArg4 - 4) << pArg1->n1714;
        pArg1->n1714 += nLocal5;
    }
    for (int nLocal7 = 0; nLocal7 < nArg4; ++nLocal7)
    {
        int nLocal8 = 3;
        if (pArg1->n1714 > 16 - nLocal8)
        {
            int nLocal9 = pArg1->atAA6[(unsigned long long)(unsigned int)g_00000001415C62E8[nLocal7]].n00;
            pArg1->n1710 |= (unsigned short)nLocal9 << pArg1->n1714;
            pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
            ++pArg1->n28;
            pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
            ++pArg1->n28;
            pArg1->n1710 = (unsigned short)((unsigned short)nLocal9 >> 16 - pArg1->n1714);
            pArg1->n1714 = nLocal8 + pArg1->n1714 - 16;
        }
        else
        {
            pArg1->n1710 |= pArg1->atAA6[(unsigned long long)(unsigned int)g_00000001415C62E8[nLocal7]].n00 << pArg1->n1714;
            pArg1->n1714 += nLocal8;
        }
    }
    sub_0000000140B62E00(pArg1, &pArg1->nBC, nArg2 - 1);
    sub_0000000140B62E00(pArg1, &pArg1->n9B0, nArg3 - 1);
}
