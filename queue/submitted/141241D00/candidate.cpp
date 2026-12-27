// The Debug build's source for this function (Iblis-2R-Debug 0x144F097C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <intrin.h>
namespace dbg_144F09A50 {
static __forceinline void sub_0000000144F09A50(int* pInfo, int nFunction, int nSub)
{
    __cpuidex(pInfo, nFunction, nSub);
}

}
namespace dbg_144F09A90 {
static __forceinline unsigned long long sub_0000000144F09A90()
{
    return _xgetbv(0);
}

}
struct Object_144F097C0;
struct Object_144F097C0_1;
struct Object_144F097C0_2;
struct Object_144F097C0
{
    char _unk0x00[0x6C];
    unsigned char n6C;                  // 0x6C
};
struct Object_144F097C0_1
{
    char _unk0x00[0xC];
    unsigned char n0C;                  // 0x0C
};
struct Object_144F097C0_2
{
    unsigned char n00;                  // 0x00
    char n01;                           // 0x01
    unsigned char n02;                  // 0x02
    unsigned char n03;                  // 0x03
    unsigned int n04;                   // 0x04
    unsigned int n08;                   // 0x08
};

extern char g_00000001415EB230[];   // 0x00000001415EB230
static __forceinline void sub_0000000144F09A50(void* a0, int a1, int a2) { dbg_144F09A50::sub_0000000144F09A50((int*)a0, a1, a2); }
static __forceinline void* sub_0000000144F09A90() { return (void*)(unsigned long long)dbg_144F09A90::sub_0000000144F09A90(); }

// 0x0000000141241D00
int sub_0000000141241D00(int nArg1)
{
    int nLocal1 = 0;
    int nLocal2 = -1;
    int nLocal3 = -1;
    int aLocal4[4];
    sub_0000000144F09A50(aLocal4, 0, 0);
    unsigned int nLocal5 = aLocal4[0];
    unsigned int nLocal6 = 0;
    if (nLocal5 >= 7)
    {
        sub_0000000144F09A50(aLocal4, 7, 0);
        nLocal6 = aLocal4[0];
    }
    if (nArg1 & 64)
    {
        sub_0000000144F09A50(aLocal4, 1, 0);
        if ((aLocal4[2] & 0xC000000) != 0xC000000)
        {
            nArg1 &= 0xFFFFFFBF;
        }
    }
    void* pLocal7;
    if (nArg1 & 64)
    {
        pLocal7 = sub_0000000144F09A90();
    }
    else
    {
        pLocal7 = (void*)1;
        if (nArg1 & 2)
        {
            pLocal7 = (void*)((long long)pLocal7 | 2);
        }
    }
    Object_144F097C0* pLocal8 = (Object_144F097C0*)g_00000001415EB230;
    Object_144F097C0_1* pLocal9 = (Object_144F097C0_1*)pLocal8;
    void* pLocal10 = &pLocal8->n6C;
    for (; pLocal9 != pLocal10; pLocal9 = (Object_144F097C0_1*)(&pLocal9->n0C))
    {
        Object_144F097C0_2* pLocal11 = (Object_144F097C0_2*)pLocal9;
        if (pLocal11->n04 > nLocal5)
        {
            continue;
        }
        if (pLocal11->n04 == 7 && pLocal11->n08 > nLocal6)
        {
            continue;
        }
        if (pLocal11->n04 != nLocal2 || pLocal11->n08 != nLocal3)
        {
            nLocal2 = pLocal11->n04;
            nLocal3 = pLocal11->n08;
            sub_0000000144F09A50(aLocal4, nLocal2, nLocal3);
        }
        if (pLocal11->n01 >= 0 && !((long long)pLocal7 & 1ULL << pLocal11->n01))
        {
            continue;
        }
        if (!(aLocal4[(unsigned int)pLocal11->n03] & 1 << pLocal11->n02))
        {
            continue;
        }
        nLocal1 |= 1 << pLocal11->n00;
    }
    return nLocal1;
}
