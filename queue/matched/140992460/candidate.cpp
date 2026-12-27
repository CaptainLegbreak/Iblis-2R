// The Debug build's source for this function (Iblis-2R-Debug 0x143216100) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1431FBA20 {
static __forceinline void* sub_00000001431FBA20(int nArg1, int nArg2)
{
    long long nLocal1 = (long long)nArg1 * (long long)nArg2;
    return (void*)(nLocal1 + 0x8000 - (long long)(nLocal1 < 0 ? (void*)1 : nullptr) >> 16);
}

}
namespace dbg_143215B90 {
struct Object_143215B90;
struct Object_143215B90_1;
struct Object_143215B90_1
{
    short n00;                              // 0x00
    unsigned short n02;                     // 0x02
    char _unk0x04[0x4];
    void** p08;                             // 0x08
    long long n10;                          // 0x10
    short* p18;                             // 0x18
    char _unk0x20[0x8];
    void** p28;                             // 0x28
    void** p30;                             // 0x30
};
struct Object_143215B90
{
    char _unk0x00[0xC];
    short n0C;                              // 0x0C
    short n0E;                              // 0x0E
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    long long n28;                          // 0x28
    void* p30;                              // 0x30
    short n38;                              // 0x38
};

static __forceinline void sub_0000000143215B90(Object_143215B90* pArg1, Object_143215B90_1* pArg2, unsigned int nArg3, int nArg4)
{
    pArg1->n0C = (short)(pArg2->n02 - (unsigned short)nArg3);
    pArg1->n0E = (short)(pArg2->n00 - (short)(unsigned short)nArg4);
    pArg1->p10 = &pArg2->p28[(unsigned long long)nArg3];
    pArg1->p18 = &pArg2->p08[(unsigned long long)nArg3];
    pArg1->p20 = &pArg2->p30[(unsigned long long)nArg3];
    pArg1->n28 = (unsigned long long)nArg3 + pArg2->n10;
    pArg1->p30 = &pArg2->p18[(unsigned long long)(unsigned int)nArg4];
    pArg1->n38 = (short)nArg3;
}

}
struct Object_143215B90;
struct Object_143215B90_1;
struct Object_143216100;
struct Object_143216100_1;
struct Object_143216100_2;
struct Object_143216100_3;
struct Object_143216100_4;
struct Object_143216100_5;
struct Object_143216100_6;
struct Object_143216100_7;
struct Object_143216100_8;
struct Object_143216100
{
    Object_143216100_4* p00;            // 0x00
    Object_143216100_7* p08;            // 0x08
    char _unk0x10[0x8];
    void* p18;                          // 0x18
    int n20;                            // 0x20
    int n24;                            // 0x24
    char _unk0x28[0x28];
    int n50;                            // 0x50
    char _unk0x54[0x4];
    void* p58;                          // 0x58
    void* p60;                          // 0x60
    char _unk0x68[0x40];
    unsigned char nA8;                  // 0xA8
    char _unk0xA9[0xB];
    unsigned short nB4;                 // 0xB4
    char _unk0xB6[0xA];
    void* pC0;                          // 0xC0
    void* pC8;                          // 0xC8
    char _unk0xD0[0x3C];
    int n10C;                           // 0x10C
    void* p110;                         // 0x110
    void* p118;                         // 0x118
};
struct Object_143216100_1
{
    char _unk0x00[0x60];
    unsigned char n60;                  // 0x60
};
struct Object_143216100_2
{
    char _unk0x00[0x2];
    short n02;                          // 0x02
    char _unk0x04[0x4];
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};
struct Object_143216100_3
{
    long long _unk0x00[1];
};
struct Object_143216100_4
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    int n08;                            // 0x08
    char _unk0x0C[0x3CC];
    int n3D8;                           // 0x3D8
};
struct Object_143216100_5
{
    int n00;                            // 0x00
    char _unk0x04[0x4];
};
struct Object_143216100_6
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    int n08;                            // 0x08
};
struct Object_143216100_7
{
    char _unk0x00[0x40];
    Object_143216100_6* p40;            // 0x40
};
struct Object_143216100_8
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    unsigned char n08;                  // 0x08
};

static __forceinline void* sub_00000001431FBA20(int a0, int a1) { return (void*)dbg_1431FBA20::sub_00000001431FBA20(a0, a1); }
int sub_00000001409991C0(void*, int, void*, int);   // 0x00000001409991C0
static __forceinline void sub_0000000143215B90(Object_143215B90* a0, Object_143215B90_1* a1, unsigned int a2, int a3) { dbg_143215B90::sub_0000000143215B90((dbg_143215B90::Object_143215B90*)a0, (dbg_143215B90::Object_143215B90_1*)a1, (unsigned int)a2, a3); }
struct TT_LoaderRec_;
int sub_0000000140992060(TT_LoaderRec_*, unsigned char);   // 0x0000000140992060
static __forceinline int Call_sub_0000000140992060(void* a0, unsigned char a1) { return (int)sub_0000000140992060((TT_LoaderRec_*)a0, (unsigned char)a1); }
extern "C" void* memcpy(void*, const void*, unsigned long long);

// 0x0000000140992460
int sub_0000000140992460(Object_143216100* pArg1)
{
    Object_143216100_1* pLocal2 = (Object_143216100_1*)pArg1->p18;
    int nLocal1 = 0;
    Object_143216100_2* pLocal3 = (Object_143216100_2*)(&pLocal2->n60);
    int nLocal4 = pLocal3->n02;
    *(Object_143216100_3*)&((long long*)pLocal3->p08)[nLocal4] = *(Object_143216100_3*)&pArg1->p58;
    *(Object_143216100_3*)&((long long*)pLocal3->p08)[nLocal4 + 1] = *(Object_143216100_3*)&pArg1->p60;
    *(Object_143216100_3*)&((long long*)pLocal3->p08)[nLocal4 + 2] = *(Object_143216100_3*)&pArg1->p110;
    *(Object_143216100_3*)&((long long*)pLocal3->p08)[nLocal4 + 3] = *(Object_143216100_3*)&pArg1->p118;
    ((unsigned char*)pLocal3->p10)[nLocal4] = 0;
    ((unsigned char*)pLocal3->p10)[nLocal4 + 1] = 0;
    ((unsigned char*)pLocal3->p10)[nLocal4 + 2] = 0;
    ((unsigned char*)pLocal3->p10)[nLocal4 + 3] = 0;
    nLocal4 += 4;
    if (pArg1->p00->n04 & 0x7FFF0000 || pArg1->p00->n08 & 0x8000)
    {
        nLocal1 = sub_00000001409991C0(pArg1->p00, pArg1->n24, pLocal3, nLocal4);
        if (!(pArg1->p00->n3D8 & 2))
        {
            pArg1->n50 = ((Object_143216100_5*)pLocal3->p08)[nLocal4 - 3].n00 - ((Object_143216100_5*)pLocal3->p08)[nLocal4 - 4].n00;
        }
        if (!(pArg1->p00->n3D8 & 16))
        {
            pArg1->n10C = ((Object_143216100_5*)pLocal3->p08)[nLocal4 - 1].n00 - ((Object_143216100_5*)pLocal3->p08)[nLocal4 - 2].n00;
        }
        if (nLocal1)
        {
            return nLocal1;
        }
    }
    if (!(pArg1->n20 & 2))
    {
        sub_0000000143215B90((Object_143215B90*)(&pArg1->nA8), (Object_143215B90_1*)(&pLocal2->n60), 0, 0);
        memcpy(pArg1->pC8, pArg1->pC0, (long long)(pArg1->nB4 + 4) << 3);
    }
    Object_143216100_8* pLocal5 = (Object_143216100_8*)pLocal3->p08;
    void* pLocal6 = (void**)pLocal3->p08 + nLocal4;
    int nLocal7 = 0;
    int nLocal8 = 0;
    unsigned char nLocal9 = 0;
    if (!(pArg1->n20 & 1))
    {
        nLocal7 = pArg1->p08->p40->n04;
        nLocal8 = pArg1->p08->p40->n08;
        nLocal9 = 1;
    }
    if (nLocal9)
    {
        for (; pLocal5 < pLocal6; pLocal5 = (Object_143216100_8*)(&pLocal5->n08))
        {
            pLocal5->n00 = (int)(long long)sub_00000001431FBA20(pLocal5->n00, nLocal7);
            pLocal5->n04 = (int)(long long)sub_00000001431FBA20(pLocal5->n04, nLocal8);
        }
    }
    if (!(pArg1->p00->n3D8 & 2) || pArg1->n20 & 2)
    {
        *(Object_143216100_3*)&pArg1->p58 = *(Object_143216100_3*)&((long long*)pLocal3->p08)[nLocal4 - 4];
        *(Object_143216100_3*)&pArg1->p60 = *(Object_143216100_3*)&((long long*)pLocal3->p08)[nLocal4 - 3];
    }
    if (!(pArg1->p00->n3D8 & 16) || pArg1->n20 & 2)
    {
        *(Object_143216100_3*)&pArg1->p110 = *(Object_143216100_3*)&((long long*)pLocal3->p08)[nLocal4 - 2];
        *(Object_143216100_3*)&pArg1->p118 = *(Object_143216100_3*)&((long long*)pLocal3->p08)[nLocal4 - 1];
    }
    if (!(pArg1->n20 & 2))
    {
        pArg1->nB4 = (unsigned short)(pArg1->nB4 + 4);
        nLocal1 = Call_sub_0000000140992060(pArg1, 0);
    }
    return nLocal1;
}
