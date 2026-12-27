// The Debug build's source for this function (Iblis-2R-Debug 0x143800C00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_143800C00;
struct Object_143800C00_1;
struct Object_143800C00_2;
struct Object_143800C00_2
{
    unsigned short n00;                     // 0x00
    unsigned short n02;                     // 0x02
};
struct Object_143800C00_1
{
    char _unk0x00[0x10];
    unsigned char* p10;                     // 0x10
    char _unk0x18[0x10];
    unsigned int n28;                       // 0x28
    char _unk0x2C[0xA78];
    Object_143800C00_2 atAA4[1];            // 0xAA4
    char _unk0xAA8[0xC68];
    unsigned short n1710;                   // 0x1710
    char _unk0x1712[0x2];
    int n1714;                              // 0x1714
};
struct Object_143800C00
{
    char _unk0x00[0x2];
    unsigned short n02;                     // 0x02
};

// 0x0000000140B62E00
void sub_0000000140B62E00(Object_143800C00_1* pArg1, Object_143800C00* pArg2, int nArg3)
{
    int nLocal1 = -1;
    int nLocal2 = pArg2[0].n02;
    int nLocal3 = 0;
    int nLocal4 = 7;
    int nLocal5 = 4;
    if (nLocal2 == 0)
    {
        nLocal4 = 138;
        nLocal5 = 3;
    }
    for (int nLocal6 = 0; nLocal6 <= nArg3; ++nLocal6)
    {
        int nLocal7 = nLocal2;
        nLocal2 = pArg2[nLocal6 + 1].n02;
        ++nLocal3;
        if (nLocal3 < nLocal4 && nLocal7 == nLocal2)
            continue;
        else if (nLocal3 < nLocal5)
        {
            do
            {
                int nLocal8 = pArg1->atAA4[nLocal7].n02;
                if (pArg1->n1714 > 16 - nLocal8)
                {
                    int nLocal9 = pArg1->atAA4[nLocal7].n00;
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
                    pArg1->n1710 |= pArg1->atAA4[nLocal7].n00 << pArg1->n1714;
                    pArg1->n1714 += nLocal8;
                }
                --nLocal3;
            } while (nLocal3 != 0);
        }
        else if (nLocal7 != 0)
        {
            if (nLocal7 != nLocal1)
            {
                int nLocal10 = pArg1->atAA4[nLocal7].n02;
                if (pArg1->n1714 > 16 - nLocal10)
                {
                    int nLocal11 = pArg1->atAA4[nLocal7].n00;
                    pArg1->n1710 |= (unsigned short)nLocal11 << pArg1->n1714;
                    pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
                    ++pArg1->n28;
                    pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
                    ++pArg1->n28;
                    pArg1->n1710 = (unsigned short)((unsigned short)nLocal11 >> 16 - pArg1->n1714);
                    pArg1->n1714 = nLocal10 + pArg1->n1714 - 16;
                }
                else
                {
                    pArg1->n1710 |= pArg1->atAA4[nLocal7].n00 << pArg1->n1714;
                    pArg1->n1714 += nLocal10;
                }
                --nLocal3;
            }
            int nLocal12 = pArg1->atAA4[16].n02;
            if (pArg1->n1714 > 16 - nLocal12)
            {
                int nLocal13 = pArg1->atAA4[16].n00;
                pArg1->n1710 |= (unsigned short)nLocal13 << pArg1->n1714;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
                ++pArg1->n28;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
                ++pArg1->n28;
                pArg1->n1710 = (unsigned short)((unsigned short)nLocal13 >> 16 - pArg1->n1714);
                pArg1->n1714 = nLocal12 + pArg1->n1714 - 16;
            }
            else
            {
                pArg1->n1710 |= pArg1->atAA4[16].n00 << pArg1->n1714;
                pArg1->n1714 += nLocal12;
            }
            int nLocal14 = 2;
            if (pArg1->n1714 > 16 - nLocal14)
            {
                int nLocal15 = nLocal3 - 3;
                pArg1->n1710 |= (unsigned short)nLocal15 << pArg1->n1714;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
                ++pArg1->n28;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
                ++pArg1->n28;
                pArg1->n1710 = (unsigned short)((unsigned short)nLocal15 >> 16 - pArg1->n1714);
                pArg1->n1714 = nLocal14 + pArg1->n1714 - 16;
            }
            else
            {
                pArg1->n1710 |= (unsigned short)(nLocal3 - 3) << pArg1->n1714;
                pArg1->n1714 += nLocal14;
            }
        }
        else if (nLocal3 <= 10)
        {
            int nLocal16 = pArg1->atAA4[17].n02;
            if (pArg1->n1714 > 16 - nLocal16)
            {
                int nLocal17 = pArg1->atAA4[17].n00;
                pArg1->n1710 |= (unsigned short)nLocal17 << pArg1->n1714;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
                ++pArg1->n28;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
                ++pArg1->n28;
                pArg1->n1710 = (unsigned short)((unsigned short)nLocal17 >> 16 - pArg1->n1714);
                pArg1->n1714 = nLocal16 + pArg1->n1714 - 16;
            }
            else
            {
                pArg1->n1710 |= pArg1->atAA4[17].n00 << pArg1->n1714;
                pArg1->n1714 += nLocal16;
            }
            int nLocal18 = 3;
            if (pArg1->n1714 > 16 - nLocal18)
            {
                int nLocal19 = nLocal3 - 3;
                pArg1->n1710 |= (unsigned short)nLocal19 << pArg1->n1714;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
                ++pArg1->n28;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
                ++pArg1->n28;
                pArg1->n1710 = (unsigned short)((unsigned short)nLocal19 >> 16 - pArg1->n1714);
                pArg1->n1714 = nLocal18 + pArg1->n1714 - 16;
            }
            else
            {
                pArg1->n1710 |= (unsigned short)(nLocal3 - 3) << pArg1->n1714;
                pArg1->n1714 += nLocal18;
            }
        }
        else
        {
            int nLocal20 = pArg1->atAA4[18].n02;
            if (pArg1->n1714 > 16 - nLocal20)
            {
                int nLocal21 = pArg1->atAA4[18].n00;
                pArg1->n1710 |= (unsigned short)nLocal21 << pArg1->n1714;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
                ++pArg1->n28;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
                ++pArg1->n28;
                pArg1->n1710 = (unsigned short)((unsigned short)nLocal21 >> 16 - pArg1->n1714);
                pArg1->n1714 = nLocal20 + pArg1->n1714 - 16;
            }
            else
            {
                pArg1->n1710 |= pArg1->atAA4[18].n00 << pArg1->n1714;
                pArg1->n1714 += nLocal20;
            }
            int nLocal22 = 7;
            if (pArg1->n1714 > 16 - nLocal22)
            {
                int nLocal23 = nLocal3 - 11;
                pArg1->n1710 |= (unsigned short)nLocal23 << pArg1->n1714;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 & 0xFF);
                ++pArg1->n28;
                pArg1->p10[(unsigned long long)pArg1->n28] = (unsigned char)(pArg1->n1710 >> 8);
                ++pArg1->n28;
                pArg1->n1710 = (unsigned short)((unsigned short)nLocal23 >> 16 - pArg1->n1714);
                pArg1->n1714 = nLocal22 + pArg1->n1714 - 16;
            }
            else
            {
                pArg1->n1710 |= (unsigned short)(nLocal3 - 11) << pArg1->n1714;
                pArg1->n1714 += nLocal22;
            }
        }
        nLocal3 = 0;
        nLocal1 = nLocal7;
        if (nLocal2 == 0)
        {
            nLocal4 = 138;
            nLocal5 = 3;
        }
        else if (nLocal7 == nLocal2)
        {
            nLocal4 = 6;
            nLocal5 = 3;
        }
        else
        {
            nLocal4 = 7;
            nLocal5 = 4;
        }
    }
}
