// The Debug build's source for this function (Iblis-2R-Debug 0x145357D50) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <stdlib.h>
#include <cstring>
namespace dbg_14535B320 {
struct Object_14535B320;
struct Object_14535B320
{
    unsigned char n00;                  // 0x00
    char _unk0x01[0x7];
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
};

static __forceinline void* sub_000000014535B320(Object_14535B320* pArg1)
{
    pArg1->n00 = 0;
    pArg1->p20 = 0;
    pArg1->p10 = 0;
    pArg1->p08 = 0;
    pArg1->p18 = 0;
    return pArg1;
}

}
namespace dbg_14535C4A0 {
static __forceinline long long sub_000000014535C4A0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_145361C20 {
struct Object_145361C20;
struct Object_145361C20
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x1];
    short n02;                              // 0x02
    short n04;                              // 0x04
};

static __forceinline void* sub_0000000145361C20(Object_145361C20* pArg1)
{
    pArg1->n00 = 0;
    pArg1->n02 = 0;
    pArg1->n04 = 0;
    return pArg1;
}

}
namespace dbg_145361A40 {
static __forceinline unsigned short sub_0000000145361A40(unsigned short nValue)
{
    return _byteswap_ushort(nValue);
}

}
namespace dbg_145361A60 {
static __forceinline unsigned short sub_0000000145361A40(unsigned short a0) { return dbg_145361A40::sub_0000000145361A40((unsigned short)a0); }

static __forceinline unsigned short sub_0000000145361A60(short* pArg1)
{
    return sub_0000000145361A40(*pArg1);
}

}
namespace dbg_145361C60 {
struct Object_145361C60;
struct Object_145361C60
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x1];
    unsigned short n02;                     // 0x02
    unsigned short n04;                     // 0x04
};

static __forceinline unsigned short sub_0000000145361A60(void* a0) { return (unsigned short)dbg_145361A60::sub_0000000145361A60((short*)a0); }

static __forceinline unsigned char sub_0000000145361C60(Object_145361C60* pArg1, long long nArg2, void* pArg3)
{
    if (pArg3 < (void*)5)
        return 0;
    long long nLocal1 = 0;
    memcpy(&pArg1->n00, (const void*)(nArg2 + nLocal1), 1);
    ++nLocal1;
    memcpy(&pArg1->n02, (const void*)(nArg2 + nLocal1), 2);
    nLocal1 += 2;
    pArg1->n02 = sub_0000000145361A60(&pArg1->n02);
    memcpy(&pArg1->n04, (const void*)(nArg2 + nLocal1), 2);
    nLocal1 += 2;
    pArg1->n04 = sub_0000000145361A60(&pArg1->n04);

    return 1;
}

}
namespace dbg_145361AB0 {
struct Object_145361C20;
struct Object_145361C60;
struct Object_145361AB0;
struct Object_145361AB0
{
    unsigned long long n00;             // 0x00
};

static __forceinline void* sub_0000000145361C20(Object_145361C20* a0) { return (void*)dbg_145361C20::sub_0000000145361C20((dbg_145361C20::Object_145361C20*)a0); }
static __forceinline unsigned char sub_0000000145361C60(Object_145361C60* a0, long long a1, void* a2) { return (unsigned char)dbg_145361C60::sub_0000000145361C60((dbg_145361C60::Object_145361C60*)a0, (long long)a1, (void*)a2); }

struct Group_145361AB0_1
{
    unsigned short nLocal1; unsigned short p;
    unsigned short nLocal2;
};

static __forceinline bool sub_0000000145361AB0(long long nArg1, void* pArg2, Object_145361AB0* pArg3)
{
    pArg3->n00 = 0;
    if (pArg2 < (void*)5)
    {
        pArg3->n00 = 5;
        return false;
    }
    Group_145361AB0_1 tGroup1;

    sub_0000000145361C20((Object_145361C20*)(&tGroup1.nLocal1));
    if (!sub_0000000145361C60((Object_145361C60*)(&tGroup1.nLocal1), nArg1, pArg2))
    {
        return false;
    }
    pArg3->n00 = (unsigned long long)(unsigned int)tGroup1.nLocal2 + 5;
    return (void*)pArg3->n00 <= pArg2;
}

}
namespace dbg_1453619B0 {
static __forceinline bool sub_0000000145361AB0(void* a0, void* a1, void* a2) { return dbg_145361AB0::sub_0000000145361AB0((long long)(unsigned long long)a0, (void*)a1, (dbg_145361AB0::Object_145361AB0*)a2); }

static __forceinline void* sub_00000001453619B0(void* pArg1, void* pArg2)
{
    void* pLocal1 = nullptr;
    if (!sub_0000000145361AB0(pArg1, pArg2, &pLocal1))
        return nullptr;
    return pLocal1;
}

}
struct Object_14535B320;
struct Object_1453618B0_1;
struct Object_145357D50;
struct Object_145357D50_1;
struct Object_145357D50_2;
struct Object_145357D50_3;
struct Object_145357D50_4;
struct Object_145357D50_5;
struct Object_145357D50_6;
struct Object_145357D50_7;
struct Object_145357D50_8;
struct Object_145357D50
{
    char _unk0x00[0x38];
    int n38;                            // 0x38
    char _unk0x3C[0x14];
    unsigned char n50;                  // 0x50
    char _unk0x51[0x27];
    unsigned char n78;                  // 0x78
    char _unk0x79[0x7];
    void* p80;                          // 0x80
    void* p88;                          // 0x88
    char _unk0x90[0x8];
    void* p98;                          // 0x98
};
struct Object_145357D50_1
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    char _unk0x10[0x10];
    void* p20;                          // 0x20
};
struct Object_145357D50_2
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    void* p08;                          // 0x08
};
struct Object_145357D50_3
{
    union { int n00; char _bytes[4]; };                            // 0x00
    int n04;                            // 0x04
    void* p08;                          // 0x08
};
struct Object_145357D50_4
{
    char _unk0x00[0xD0];
    void* pD0;                          // 0xD0
};
struct Object_145357D50_5
{
    unsigned int n00;                   // 0x00
};
struct Object_145357D50_6
{
    unsigned int n00;                   // 0x00
    char _unk0x04[0x4];
    void* p08;                          // 0x08
};
struct Object_145357D50_7
{
    long long _unk0x00[5];
};
struct Object_145357D50_8
{
    long long _unk0x00[6];
};

static __forceinline void* sub_000000014535B320(Object_14535B320* a0) { return (void*)dbg_14535B320::sub_000000014535B320((dbg_14535B320::Object_14535B320*)a0); }
static __forceinline void* sub_000000014535C4A0(void* a0) { return (void*)(unsigned long long)dbg_14535C4A0::sub_000000014535C4A0((char*)a0); }
struct Filter_1413B03F0;
void sub_00000001413B03F0(Filter_1413B03F0*, int, char const*);   // 0x00000001413B03F0
static __forceinline void Call_sub_00000001413B03F0(Object_1453618B0_1* a0, int a1, void* a2) { sub_00000001413B03F0((Filter_1413B03F0*)a0, a1, (char const*)a2); }
static __forceinline void* sub_00000001453619B0(void* a0, void* a1) { return (void*)dbg_1453619B0::sub_00000001453619B0((void*)a0, (void*)a1); }
struct Library_1413AE050;
Library_1413AE050* sub_00000001413AE050();   // 0x00000001413AE050
static __forceinline void* Call_sub_00000001413AE050() { return (void*)sub_00000001413AE050(); }

// 0x00000001413AB720
bool sub_00000001413AB720(Object_145357D50* pArg1, Object_145357D50_1* pArg2)
{
    if (pArg1->n78)
    {
        return true;
    }
    void* pLocal1 = (void*)((long long)pArg2->p00 + (long long)pArg2->p20);
    void* pLocal2 = sub_00000001453619B0(pLocal1, (void*)((char*)pArg2->p08 - (char*)pArg2->p20));
    if (!pLocal2)
    {
        return false;
    }
    Object_145357D50_2 aLocal3[4];
    aLocal3[0].p08 = pLocal1;
    aLocal3[0].n00 = *(int*)((char*)&pLocal2 + 0);
    aLocal3[0].n04 = 1;
    aLocal3[1].n04 = 0;
    aLocal3[2].n04 = 0;
    aLocal3[3].n04 = 0;
    Object_145357D50_3 tLocal4;
    tLocal4.n00 = 0;
    tLocal4.n04 = 4;
    tLocal4.p08 = aLocal3;
    void* pLocal5 = &pArg1->n50;
    int nLocal6 = ((int (*)(void*, void*, int, int))((Object_145357D50_4*)sub_000000014535C4A0(Call_sub_00000001413AE050()))->pD0)(pLocal5, &tLocal4, 0, 0);
    if (nLocal6 == -0x7FF6FCE8)
    {
        return false;
    }
    if (nLocal6 == 0x90317)
    {
        pArg1->n38 = 2;
        return false;
    }
    if (nLocal6 && nLocal6 != 0x90321 && nLocal6 != 0x90317)
    {
        Call_sub_00000001413B03F0((Object_1453618B0_1*)pArg1, 1, (void*)"schannel decrypt failed");
        pArg1->n38 = 2;
        return false;
    }
    if (nLocal6 == 0x90321)
    {
        pArg1->n38 = 1;
    }
    Object_145357D50_6* pLocal7 = 0;
    Object_145357D50_5* pLocal8 = 0;
    int nLocal9 = 1;
    for (; nLocal9 < 4; ++nLocal9)
    {
        if (!pLocal7 && aLocal3[nLocal9].n04 == 1)
        {
            pLocal7 = (Object_145357D50_6*)(&aLocal3[nLocal9]);
        }
        if (!pLocal8 && aLocal3[nLocal9].n04 == 5)
        {
            pLocal8 = (Object_145357D50_5*)(&aLocal3[nLocal9]);
        }
    }
    void* pLocal10 = pLocal8 ? (void*)((char*)pLocal2 - (unsigned long long)pLocal8->n00) : (void*)pLocal2;
    if (!pLocal7 || !pLocal7->n00)
    {
        pArg2->p20 = (void*)((long long)pArg2->p20 + (long long)pLocal10);
        return false;
    }
    Object_145357D50_8 tLocal11;
    *(Object_145357D50_7*)(&pArg1->n78) = *(Object_145357D50_7*)sub_000000014535B320((Object_14535B320*)(&tLocal11));
    pArg1->n78 = 1;
    pArg1->p80 = pLocal7->p08;
    pArg1->p88 = (void*)(unsigned long long)pLocal7->n00;
    pArg1->p98 = pLocal10;
    return true;
}
