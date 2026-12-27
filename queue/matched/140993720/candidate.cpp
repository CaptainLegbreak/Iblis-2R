// The Debug build's source for this function (Iblis-2R-Debug 0x143218330) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1431FBA20 {
static __forceinline void* sub_00000001431FBA20(int nArg1, int nArg2)
{
    long long nLocal1 = (long long)nArg1 * (long long)nArg2;
    return (void*)(nLocal1 + 0x8000 - (long long)(nLocal1 < 0 ? (void*)1 : nullptr) >> 16);
}

}
namespace dbg_1431FBA80 {
static __forceinline long FT_DivFix(long nArg1, long nArg2)
{
    int nLocal1 = 1;
    long long nLocal2 = nArg1;
    unsigned long long nLocal3 = nArg2;
    do
    {
        if (nArg1 < 0)
        {
            nLocal2 = 0 - nLocal2;
            nLocal1 = -nLocal1;
        }
    } while (0);
    do
    {
        if (nArg2 < 0)
        {
            nLocal3 = 0 - nLocal3;
            nLocal1 = -nLocal1;
        }
    } while (0);
    void* pLocal4 = nLocal3 > 0 ? (void*)(((nLocal2 << 16) + (nLocal3 >> 1)) / nLocal3) : (void*)0x7FFFFFFF;
    int nLocal5 = (int)pLocal4;
    return nLocal1 < 0 ? 0 - nLocal5 : nLocal5;
}

}
namespace dbg_143203BD0 {
struct Object_143203BD0;
struct Object_143203BD0_1;
struct Object_143203BD0_2;
struct Object_143203BD0
{
    char _unk0x00[0x2];
    short n02;                          // 0x02
    char _unk0x04[0x4];
    void* p08;                          // 0x08
};
struct Object_143203BD0_1
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned char n08;                  // 0x08
};
struct Object_143203BD0_2
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
};

static __forceinline void sub_0000000143203BD0(Object_143203BD0* pArg1, Object_143203BD0_2* pArg2)
{
    if (pArg1 && pArg2)
    {
        int nLocal1;
        int nLocal2;
        int nLocal3;
        int nLocal4;
        if (!pArg1->n02)
        {
            nLocal1 = 0;
            nLocal2 = 0;
            nLocal3 = 0;
            nLocal4 = 0;
        }
        else
        {
            Object_143203BD0_1* pLocal5 = (Object_143203BD0_1*)pArg1->p08;
            void* pLocal6 = (void**)pLocal5 + (long long)pArg1->n02;
            nLocal3 = pLocal5->n00;
            nLocal1 = nLocal3;
            nLocal4 = pLocal5->n04;
            nLocal2 = nLocal4;
            pLocal5 = (Object_143203BD0_1*)(&pLocal5->n08);
            for (; pLocal5 < pLocal6; pLocal5 = (Object_143203BD0_1*)(&pLocal5->n08))
            {
                int nLocal7 = pLocal5->n00;
                if (nLocal7 < nLocal1)
                {
                    nLocal1 = nLocal7;
                }
                if (nLocal7 > nLocal3)
                {
                    nLocal3 = nLocal7;
                }
                int nLocal8 = pLocal5->n04;
                if (nLocal8 < nLocal2)
                {
                    nLocal2 = nLocal8;
                }
                if (nLocal8 > nLocal4)
                {
                    nLocal4 = nLocal8;
                }
            }
        }
        pArg2->n00 = nLocal1;
        pArg2->n08 = nLocal3;
        pArg2->n04 = nLocal2;
        pArg2->n0C = nLocal4;
    }
}

}
namespace dbg_143210790 {
struct Object_143210790;
struct Object_143210790_1;
struct Object_143210790_1
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};
struct Object_143210790
{
    char _unk0x00[0x400];
    Object_143210790_1* p400;               // 0x400
    char _unk0x408[0x4];
    unsigned int n40C;                      // 0x40C
    unsigned int n410;                      // 0x410
    char _unk0x414[0x4];
    unsigned char* p418;                    // 0x418
};

static __forceinline void* sub_0000000143210790(Object_143210790* pArg1, int nArg2, unsigned int nArg3)
{
    long long nLocal1 = 0;
    unsigned int nLocal2 = pArg1->n410;
    long long nLocal3 = (long long)(&pArg1->p400->n08);
    for (unsigned int nLocal4 = 0; nLocal4 < pArg1->n40C; ++nLocal4)
    {
        if (pArg1->p418[(unsigned long long)nLocal4] == nArg2)
        {
            nArg3 += 2;
            if (nArg3 < nLocal2)
                nLocal1 = nLocal3 + (unsigned long long)(nLocal4 * nLocal2) + (unsigned long long)nArg3;
            break;
        }
    }
    return (void*)nLocal1;
}

}
struct Object_143203BD0;
struct Object_143203BD0_2;
struct Object_143210790;
struct Object_143218330;
struct Object_143218330_1;
struct Object_143218330_2;
struct Object_143218330_3;
struct Object_143218330_4;
struct Object_143218330_5;
struct Object_143218330_6;
struct Object_143218330_7;
struct Object_143218330_8;
struct Object_143218330_9;
struct Object_143218330
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    char _unk0x18[0x8];
    int n20;                            // 0x20
    char _unk0x24[0x14];
    unsigned char n38;                  // 0x38
    char _unk0x39[0x17];
    int n50;                            // 0x50
    char _unk0x54[0x4];
    int n58;                            // 0x58
    char _unk0x5C[0x4];
    int n60;                            // 0x60
    char _unk0x64[0x84];
    Object_143218330_8* pE8;            // 0xE8
    char _unk0xF0[0x24];
    int n114;                           // 0x114
    char _unk0x118[0x4];
    int n11C;                           // 0x11C
};
struct Object_143218330_1
{
    char _unk0x00[0x90];
    void* p90;                          // 0x90
    char _unk0x98[0xA4];
    short n13C;                         // 0x13C
    short n13E;                         // 0x13E
    char _unk0x140[0x50];
    unsigned char n190;                 // 0x190
    char _unk0x191[0x29];
    unsigned short n1BA;                // 0x1BA
    char _unk0x1BC[0x4C];
    unsigned short n208;                // 0x208
    char _unk0x20A[0x44];
    short n24E;                         // 0x24E
    short n250;                         // 0x250
    char _unk0x252[0x2A];
    int n27C;                           // 0x27C
};
struct Object_143218330_2
{
    unsigned short n00;                 // 0x00
    char _unk0x02[0x6];
    int n08;                            // 0x08
};
struct Object_143218330_3
{
    char _unk0x00[0x40];
    Object_143218330_2* p40;            // 0x40
};
struct Object_143218330_4
{
    char _unk0x00[0x30];
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    int n3C;                            // 0x3C
    int n40;                            // 0x40
    int n44;                            // 0x44
    int n48;                            // 0x48
    int n4C;                            // 0x4C
    int n50;                            // 0x50
    int n54;                            // 0x54
    char _unk0x58[0x8];
    int n60;                            // 0x60
    char _unk0x64[0x34];
    unsigned char n98;                  // 0x98
};
struct Object_143218330_5
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
};
struct Object_143218330_6
{
    long long _unk0x00[2];
};
struct Object_143218330_7
{
    char _unk0x00[0x78];
    int n78;                            // 0x78
};
struct Object_143218330_8
{
    char _unk0x00[0x373];
    unsigned char n373;                 // 0x373
};
struct Object_143218330_9
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_00000001431FBA20(int a0, int a1) { return (int)(unsigned long long)dbg_1431FBA20::sub_00000001431FBA20(a0, a1); }
static __forceinline long FT_DivFix(long a0, long a1) { return dbg_1431FBA80::FT_DivFix(a0, a1); }
static __forceinline void sub_0000000143203BD0(Object_143203BD0* a0, Object_143203BD0_2* a1) { dbg_143203BD0::sub_0000000143203BD0((dbg_143203BD0::Object_143203BD0*)a0, (dbg_143203BD0::Object_143203BD0_2*)a1); }
static __forceinline void* sub_0000000143210790(Object_143210790* a0, int a1, unsigned int a2) { return (void*)dbg_143210790::sub_0000000143210790((dbg_143210790::Object_143210790*)a0, a1, (unsigned int)a2); }

// 0x0000000140993720
int sub_0000000140993720(Object_143218330* pArg1, unsigned int nArg2)
{
    Object_143218330_1* pLocal1 = (Object_143218330_1*)pArg1->p00;
    Object_143218330_7* pLocal2 = (Object_143218330_7*)pLocal1->p90;
    Object_143218330_4* pLocal3 = (Object_143218330_4*)pArg1->p10;
    Object_143218330_3* pLocal4 = (Object_143218330_3*)pArg1->p08;
    int nLocal5 = 0x10000;
    if (!(pArg1->n20 & 1))
    {
        nLocal5 = pLocal4->p40->n08;
    }
    Object_143218330_5 tLocal6;
    if (pLocal3->n60 != 0x636F6D70)
    {
        sub_0000000143203BD0((Object_143203BD0*)(&pLocal3->n98), (Object_143203BD0_2*)(&tLocal6));
    }
    else
    {
        *(Object_143218330_6*)(&tLocal6) = *(Object_143218330_6*)(&pArg1->n38);
    }
    pLocal3->n50 = pArg1->n50;
    pLocal3->n38 = tLocal6.n00;
    pLocal3->n3C = tLocal6.n0C;
    pLocal3->n40 = pArg1->n60 - pArg1->n58;
    if ((pLocal2->n78 != 40 || !pArg1->pE8 || !pArg1->pE8->n373) && !pLocal1->n27C && !(pArg1->n20 & 2) && !(pArg1->n20 & 0x200000))
    {
        Object_143218330_9* pLocal7 = (Object_143218330_9*)sub_0000000143210790((Object_143210790*)pLocal1, pLocal4->p40->n00, nArg2);
        if (pLocal7)
        {
            pLocal3->n40 = pLocal7->n00 * 64;
        }
    }
    pLocal3->n30 = tLocal6.n08 - tLocal6.n00;
    pLocal3->n34 = tLocal6.n0C - tLocal6.n04;
    int nLocal8;
    int nLocal9;
    if (pLocal1->n190 && pLocal1->n1BA > 0)
    {
        nLocal8 = (short)FT_DivFix(pArg1->n114 - tLocal6.n0C, nLocal5);
        if (pArg1->n114 <= pArg1->n11C)
        {
            nLocal9 = 0;
        }
        else
        {
            nLocal9 = (unsigned short)FT_DivFix(pArg1->n114 - pArg1->n11C, nLocal5);
        }
    }
    else
    {
        int nLocal10 = (short)FT_DivFix(tLocal6.n0C - tLocal6.n04, nLocal5);
        if (pLocal1->n208 != 0xFFFF)
        {
            nLocal9 = pLocal1->n24E - pLocal1->n250;
        }
        else
        {
            nLocal9 = pLocal1->n13C - pLocal1->n13E;
        }
        nLocal8 = (nLocal9 - nLocal10) / 2;
    }
    pLocal3->n54 = nLocal9;
    if (!(pArg1->n20 & 1))
    {
        nLocal8 = sub_00000001431FBA20(nLocal8, nLocal5);
        nLocal9 = sub_00000001431FBA20(nLocal9, nLocal5);
    }
    pLocal3->n44 = pLocal3->n38 - pLocal3->n40 / 2;
    pLocal3->n48 = nLocal8;
    pLocal3->n4C = nLocal9;
    return 0;
}
