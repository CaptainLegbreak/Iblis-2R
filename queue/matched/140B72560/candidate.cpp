// The Debug build's source for this function (Iblis-2R-Debug 0x1438287C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <emmintrin.h>
#include <cstring>
namespace dbg_1438282E0 {
static __forceinline bool sub_00000001438282E0(unsigned short* pArg1)
{
    if (*pArg1 != 0x5A4D)
        return false;
    return true;
}

}
namespace dbg_1438282A0 {
static __forceinline int sub_00000001438282A0(unsigned short* pArg1)
{
    if (*pArg1 == 267)
        return 1;
    else if (*pArg1 == 523)
        return 2;
    else
        return 0;
}

}
namespace dbg_143828310 {
struct Object_143828310;
struct Object_143828310
{
    int n00;                            // 0x00
    char _unk0x04[0x14];
    unsigned char n18;                  // 0x18
};

static __forceinline int sub_00000001438282A0(void* a0) { return dbg_1438282A0::sub_00000001438282A0((unsigned short*)a0); }

static __forceinline bool sub_0000000143828310(Object_143828310* pArg1)
{
    if (pArg1->n00 != 0x4550)
    {
        return false;
    }
    if (!sub_00000001438282A0(&pArg1->n18))
    {
        return false;
    }
    return true;
}

}
namespace dbg_143828420 {
struct Object_143828420;
struct Object_143828420_1;
struct Object_143828420_2;
struct Object_143828420_3;
struct Object_143828420_2
{
    int n00;                            // 0x00
    int n04;                            // 0x04
};
struct Object_143828420
{
    char _unk0x00[0x6C];
    unsigned int n6C;                   // 0x6C
    Object_143828420_2 a70[1];
};
struct Object_143828420_1
{
    int n00;                            // 0x00
};
struct Object_143828420_3
{
    int n00;                            // 0x00
};

static __forceinline void sub_0000000143828420(void* pArg1, Object_143828420_1* pArg2, Object_143828420_3* pArg3)
{
    Object_143828420* pLocal1 = (Object_143828420*)pArg1;
    if (pLocal1->n6C <= 6)
    {
        return;
    }
    pArg2->n00 = pLocal1->a70[6].n00;
    pArg3->n00 = pLocal1->a70[6].n04;
}

}
namespace dbg_143828490 {
struct Object_143828490;
struct Object_143828490_1;
struct Object_143828490_2;
struct Object_143828490_3;
struct Object_143828490_2
{
    int n00;                            // 0x00
    int n04;                            // 0x04
};
struct Object_143828490
{
    char _unk0x00[0x5C];
    unsigned int n5C;                   // 0x5C
    Object_143828490_2 a60[1];
};
struct Object_143828490_1
{
    int n00;                            // 0x00
};
struct Object_143828490_3
{
    int n00;                            // 0x00
};

static __forceinline void sub_0000000143828490(void* pArg1, Object_143828490_1* pArg2, Object_143828490_3* pArg3)
{
    Object_143828490* pLocal1 = (Object_143828490*)pArg1;
    if (pLocal1->n5C <= 6)
    {
        return;
    }
    pArg2->n00 = pLocal1->a60[6].n00;
    pArg3->n00 = pLocal1->a60[6].n04;
}

}
namespace dbg_143828350 {
static __forceinline int sub_00000001438282A0(void* a0) { return dbg_1438282A0::sub_00000001438282A0((unsigned short*)a0); }
static __forceinline void sub_0000000143828420(void* a0, void* a1, void* a2) { dbg_143828420::sub_0000000143828420((void*)a0, (dbg_143828420::Object_143828420_1*)a1, (dbg_143828420::Object_143828420_3*)a2); }
static __forceinline void sub_0000000143828490(void* a0, void* a1, void* a2) { dbg_143828490::sub_0000000143828490((void*)a0, (dbg_143828490::Object_143828490_1*)a1, (dbg_143828490::Object_143828490_3*)a2); }

static __forceinline bool sub_0000000143828350(void* pArg1, int* pArg2, unsigned int* pArg3)
{
    int nLocal1 = sub_00000001438282A0(pArg1);
    if (nLocal1 == 0)
        return false;
    *pArg2 = 0;
    *pArg3 = 0xFFFFFFFF;
    if (nLocal1 == 2)
        sub_0000000143828420(pArg1, pArg2, pArg3);
    else
        sub_0000000143828490(pArg1, pArg2, pArg3);
    return *pArg2 == 0 && *pArg3 == 0 || *pArg2 != 0 && (unsigned long long)*pArg3 >= 28;
}

}
namespace dbg_1438233E0 {
struct Object_1438233E0;
struct Object_1438233E0
{
    int n00;                                // 0x00
    short n04;                              // 0x04
    short n06;                              // 0x06
    int an08[1];                            // 0x08
};

static __forceinline void sub_00000001438233E0(Object_1438233E0* pArg1)
{
    pArg1->n00 = 0;
    pArg1->n04 = 0;
    pArg1->n06 = 0;
    pArg1->an08[0] = 0;
    pArg1->an08[1] = 0;
}

}
namespace dbg_143823200 {
static __forceinline void sub_00000001438233E0(void* a0) { dbg_1438233E0::sub_00000001438233E0((dbg_1438233E0::Object_1438233E0*)a0); }

static __forceinline void* sub_0000000143823200(void* pThis)
{
    sub_00000001438233E0(pThis);
    return pThis;
}

}
namespace dbg_143828500 {
struct Object_143828500;
struct Object_143828500_1;
struct Object_143828500_2;
struct Object_143828500_3;
struct Object_143828500
{
    char _unk0x00[0x20C];
    int n20C;                           // 0x20C
    unsigned char n210;                 // 0x210
};
struct Object_143828500_1
{
    char _unk0x00[0x8];
    int n08;                            // 0x08
};
struct Object_143828500_2
{
    long long _unk0x00[2];
};
struct Object_143828500_3
{
    long long _unk0x00[2];
};

static __forceinline void sub_0000000143828500(Object_143828500_1* pArg1, Object_143828500* pArg2)
{
    pArg2->n20C = pArg1->n08;
    Object_143828500_2 tLocal1;
    dbg_143823200::sub_0000000143823200((void*)&tLocal1);
    *(Object_143828500_3*)(&pArg2->n210) = *(Object_143828500_3*)(&tLocal1);
}

}
namespace dbg_143AF6BF0 {
struct Float3
{
    float x, y, z;
};

struct Block
{
    __m128 v[3];
};

void* strncpy_s(const Float3* pSrc, Float3* pDst, const Float3* pEnd, const unsigned int* pIndex);   // 0x00000001414FC9F4
// iblis: differs the caller uses what it returns

static __forceinline void* sub_0000000143AF6BF0(const Float3* pSrc, Float3* pDst, const Float3* pEnd, const unsigned int* pIndex)
{
    return (void*)strncpy_s(pSrc, pDst, pEnd, pIndex);
}

}
namespace dbg_1438291C0 {
static __forceinline void* PathJoin(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_143AF6BF0::sub_0000000143AF6BF0((const dbg_143AF6BF0::Float3*)a0, (dbg_143AF6BF0::Float3*)a1, (const dbg_143AF6BF0::Float3*)a2, (const unsigned int*)a3); }

static __forceinline void* sub_00000001438291C0(void* pArg1, void* pArg2, void* pArg3)
{
    return PathJoin(pArg1, (void*)0x100, pArg2, pArg3);
}

}
namespace dbg_143828630 {
struct Object_143828630;
struct Object_143828630_1;
struct Object_143828630_1
{
    char _unk0x00[0x10C];
    unsigned char n10C;                     // 0x10C
    char _unk0x10D[0x113];
    int n220;                               // 0x220
};
struct Object_143828630
{
    char _unk0x00[0xC];
    int n0C;                                // 0x0C
    unsigned char n10;                      // 0x10
};

static __forceinline void sub_0000000143828500(void* a0, void* a1) { dbg_143828500::sub_0000000143828500((dbg_143828500::Object_143828500_1*)a0, (dbg_143828500::Object_143828500*)a1); }
static __forceinline int sub_00000001438291C0(void* a0, void* a1, void* a2) { return (int)(unsigned long long)dbg_1438291C0::sub_00000001438291C0((void*)a0, (void*)a1, (void*)a2); }

static __forceinline unsigned char sub_0000000143828630(Object_143828630* pArg1, Object_143828630_1* pArg2)
{
    Object_143828630* pLocal1 = pArg1;
    sub_00000001438291C0(&pArg2->n10C, &pLocal1->n10, (void*)-1);
    pArg2->n220 = pLocal1->n0C;
    sub_0000000143828500(pLocal1, pArg2);
    return 1;
}

}
namespace dbg_143828580 {
struct Object_143828580;
struct Object_143828580_1;
struct Object_143828580_1
{
    char _unk0x00[0x4];
    unsigned char n04;                      // 0x04
};
struct Object_143828580
{
    char _unk0x00[0x210];
    unsigned char n210;                     // 0x210
};

static __forceinline void* sub_0000000143828580(Object_143828580_1* pArg1, Object_143828580* pArg2)
{
    return memcpy(&pArg2->n210, (const void*)(&pArg1->n04), 16);
}

}
namespace dbg_1438286A0 {
struct Object_1438286A0;
struct Object_1438286A0_1;
struct Object_1438286A0_1
{
    char _unk0x00[0x10C];
    unsigned char n10C;                     // 0x10C
    char _unk0x10D[0x113];
    int n220;                               // 0x220
};
struct Object_1438286A0
{
    char _unk0x00[0x14];
    int n14;                                // 0x14
    unsigned char n18;                      // 0x18
};

static __forceinline void* sub_0000000143828580(void* a0, void* a1) { return (void*)dbg_143828580::sub_0000000143828580((dbg_143828580::Object_143828580_1*)a0, (dbg_143828580::Object_143828580*)a1); }
static __forceinline int sub_00000001438291C0(void* a0, void* a1, void* a2) { return (int)(unsigned long long)dbg_1438291C0::sub_00000001438291C0((void*)a0, (void*)a1, (void*)a2); }

static __forceinline unsigned char sub_00000001438286A0(Object_1438286A0* pArg1, Object_1438286A0_1* pArg2)
{
    Object_1438286A0* pLocal1 = pArg1;
    sub_00000001438291C0(&pArg2->n10C, &pLocal1->n18, (void*)-1);
    pArg2->n220 = pLocal1->n14;
    sub_0000000143828580(pLocal1, pArg2);
    return 1;
}

}
namespace dbg_1438285C0 {
static __forceinline unsigned char sub_0000000143828630(void* a0, void* a1) { return (unsigned char)dbg_143828630::sub_0000000143828630((dbg_143828630::Object_143828630*)a0, (dbg_143828630::Object_143828630_1*)a1); }
static __forceinline unsigned char sub_00000001438286A0(void* a0, void* a1) { return (unsigned char)dbg_1438286A0::sub_00000001438286A0((dbg_1438286A0::Object_1438286A0*)a0, (dbg_1438286A0::Object_1438286A0_1*)a1); }

static __forceinline unsigned char sub_00000001438285C0(int* pArg1, int nArg2, void* pArg3)
{
    if ((unsigned long long)(unsigned int)nArg2 < 4)
        return 0;
    int nLocal1 = *pArg1;
    if (nLocal1 == 0x3031424E)
        return sub_0000000143828630(pArg1, pArg3);
    else if (nLocal1 == 0x53445352)
        return sub_00000001438286A0(pArg1, pArg3);
    return 0;
}

}
namespace dbg_143828710 {
struct Object_143828710;
struct Object_143828710
{
    char _unk0x00[0xC];
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    unsigned int n14;                       // 0x14
    char _unk0x18[0x4];
};

static __forceinline unsigned char sub_00000001438285C0(void* a0, int a1, void* a2) { return (unsigned char)dbg_1438285C0::sub_00000001438285C0((int*)a0, a1, (void*)a2); }

static __forceinline unsigned char sub_0000000143828710(long long nArg1, Object_143828710* pArg2, int nArg3, void* pArg4)
{
    unsigned int nLocal1 = (unsigned int)((unsigned long long)(unsigned int)nArg3 / 28);
    for (unsigned int nLocal2 = 0; nLocal2 < nLocal1; ++nLocal2, ++pArg2)
    {
        long long nLocal3 = nArg1 + (unsigned long long)pArg2->n14;
        if (pArg2->n0C == 2 && sub_00000001438285C0((void*)nLocal3, pArg2->n10, pArg4))
            return 1;
    }
    return 0;
}

}
struct Object_143828710;
struct Object_1438287C0;
struct Object_1438287C0_1;
struct Object_1438287C0_2;
struct Object_1438287C0_2
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    char _unk0x0C[0xC];
    unsigned char n18;                      // 0x18
    char _unk0x19[0x37];
    int n50;                                // 0x50
};
struct Object_1438287C0_1
{
    char _unk0x00[0x28];
    unsigned short an28[1];                 // 0x28
    char _unk0x2A[0x12];
    int n3C;                                // 0x3C
};
struct Object_1438287C0
{
    Object_1438287C0_1* p00;                // 0x00
    int n08;                                // 0x08
    char _unk0x0C[0x218];
    int n224;                               // 0x224
    int n228;                               // 0x228
};

static __forceinline bool sub_00000001438282E0(unsigned short* a0) { return dbg_1438282E0::sub_00000001438282E0((unsigned short*)a0); }
static __forceinline bool sub_0000000143828310(void* a0) { return dbg_143828310::sub_0000000143828310((dbg_143828310::Object_143828310*)a0); }
static __forceinline bool sub_0000000143828350(void* a0, int* a1, unsigned int* a2) { return dbg_143828350::sub_0000000143828350((void*)a0, (int*)a1, (unsigned int*)a2); }
static __forceinline unsigned char sub_0000000143828710(long long a0, Object_143828710* a1, int a2, void* a3) { return (unsigned char)dbg_143828710::sub_0000000143828710((long long)a0, (dbg_143828710::Object_143828710*)a1, a2, (void*)a3); }

// 0x0000000140B72560
bool sub_0000000140B72560(Object_1438287C0_1* pArg1, Object_1438287C0* pArg2)
{
    pArg2->p00 = pArg1;
    Object_1438287C0_1* pLocal1 = pArg1;
    if (!sub_00000001438282E0((unsigned short*)pLocal1))
        return false;
    Object_1438287C0_2* pLocal2 = (Object_1438287C0_2*)((long long)pLocal1 + (long long)pLocal1->n3C);
    if (!sub_0000000143828310(pLocal2))
        return false;
    pArg2->n08 = pLocal2->n50;
    pArg2->n224 = pLocal2->n08;
    if (pLocal1->an28[8] == 0xB74F && pLocal1->an28[9] == 0x2D98)
    {
        pArg2->n228 = (pLocal1->an28[7] << 16) + pLocal1->an28[6];
        if (pArg2->n228 != 0)
            pArg2->n228 *= -37063237;
    }
    unsigned int nLocal3 = 0;
    unsigned int nLocal4 = 0;
    if (sub_0000000143828350(&pLocal2->n18, (int*)(&nLocal3), &nLocal4) && nLocal3 != 0 && nLocal4 != 0)
    {
        Object_143828710* pLocal5 = (Object_143828710*)((long long)pArg1 + (unsigned long long)nLocal3);
        if ((unsigned long long)nLocal4 >= 28)
            sub_0000000143828710((long long)pArg1, pLocal5, nLocal4, pArg2);
    }
    return true;
}
