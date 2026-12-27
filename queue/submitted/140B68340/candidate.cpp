// The Debug build's source for this function (Iblis-2R-Debug 0x143809EE0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143809E60 {
struct Object_143809E60;
struct Object_143809E60
{
    char _unk0x00[0x7C];
    int n7C;                                // 0x7C
    unsigned char an80[1];                  // 0x80
    char _unk0x81[0xFF];
    unsigned char an180[1];                 // 0x180
};

static __forceinline void sub_0000000143809E60(Object_143809E60* pArg1)
{
    pArg1->n7C = 0;
    for (int nLocal1 = 0; nLocal1 < 256; ++nLocal1)
    {
        if (pArg1->an80[nLocal1])
        {
            pArg1->an180[nLocal1] = (unsigned char)pArg1->n7C;
            ++pArg1->n7C;
        }
    }
}

}
struct Object_143809EE0;
struct Object_143809EE0_1;
struct Object_143809EE0_1
{
    unsigned char an00[1];                  // 0x00
    char _unk0x01[0xFF];
};
struct Object_143809EE0
{
    char _unk0x00[0x38];
    int* p38;                               // 0x38
    unsigned char* p40;                     // 0x40
    short* p48;                             // 0x48
    char _unk0x50[0x1C];
    int n6C;                                // 0x6C
    char _unk0x70[0xC];
    int n7C;                                // 0x7C
    char _unk0x80[0x100];
    unsigned char an180[1];                 // 0x180
    char _unk0x181[0x11B];
    int n29C;                               // 0x29C
    int an2A0[1];                           // 0x2A0
};

static __forceinline void sub_0000000143809E60(void* a0) { dbg_143809E60::sub_0000000143809E60((dbg_143809E60::Object_143809E60*)a0); }

// 0x0000000140B68340
void sub_0000000140B68340(Object_143809EE0* pArg1)
{
    int* pLocal1 = pArg1->p38;
    unsigned char* pLocal2 = pArg1->p40;
    short* pLocal3 = pArg1->p48;
    sub_0000000143809E60(pArg1);
    int nLocal4 = pArg1->n7C + 1;
    int nLocal5 = 0;
    for (; nLocal5 <= nLocal4; ++nLocal5)
    {
        pArg1->an2A0[nLocal5] = 0;
    }
    int nLocal6 = 0;
    int nLocal7 = 0;
    nLocal5 = 0;
    Object_143809EE0_1 tLocal8;
    for (; nLocal5 < pArg1->n7C; ++nLocal5)
    {
        tLocal8.an00[nLocal5] = (unsigned char)nLocal5;
    }
    nLocal5 = 0;
    for (; nLocal5 < pArg1->n6C; ++nLocal5)
    {
        do
        {
        } while (0);
        int nLocal9 = pLocal1[nLocal5] - 1;
        if (nLocal9 < 0)
            nLocal9 += pArg1->n6C;
        unsigned char nLocal10 = pArg1->an180[(unsigned long long)(unsigned int)pLocal2[nLocal9]];
        do
        {
        } while (0);
        if (tLocal8.an00[0] == nLocal10)
            ++nLocal7;
        else
        {
            if (nLocal7 > 0)
            {
                --nLocal7;
                while (true)
                {
                    if (nLocal7 & 1)
                    {
                        pLocal3[nLocal6] = 1;
                        ++nLocal6;
                        ++pArg1->an2A0[1];
                    }
                    else
                    {
                        pLocal3[nLocal6] = 0;
                        ++nLocal6;
                        ++pArg1->an2A0[0];
                    }
                    if (nLocal7 < 2)
                        break;
                    nLocal7 = (nLocal7 - 2) / 2;
                }
                nLocal7 = 0;
            }
            unsigned char nLocal11 = tLocal8.an00[1];
            tLocal8.an00[1] = tLocal8.an00[0];
            unsigned char* pLocal12 = &tLocal8.an00[1];
            unsigned char nLocal13 = nLocal10;
            while (nLocal13 != nLocal11)
            {
                ++pLocal12;
                unsigned char nLocal14 = nLocal11;
                nLocal11 = *pLocal12;
                *pLocal12 = nLocal14;
            }
            tLocal8.an00[0] = nLocal11;
            nLocal9 = (int)((long long)pLocal12 - (long long)(&tLocal8.an00[0]));
            pLocal3[nLocal6] = (short)(nLocal9 + 1);
            ++nLocal6;
            ++pArg1->an2A0[nLocal9 + 1];
        }
    }
    if (nLocal7 > 0)
    {
        --nLocal7;
        while (true)
        {
            if (nLocal7 & 1)
            {
                pLocal3[nLocal6] = 1;
                ++nLocal6;
                ++pArg1->an2A0[1];
            }
            else
            {
                pLocal3[nLocal6] = 0;
                ++nLocal6;
                ++pArg1->an2A0[0];
            }
            if (nLocal7 < 2)
                break;
            nLocal7 = (nLocal7 - 2) / 2;
        }
        nLocal7 = 0;
    }
    pLocal3[nLocal6] = (short)nLocal4;
    ++nLocal6;
    ++pArg1->an2A0[nLocal4];
    pArg1->n29C = nLocal6;
}
