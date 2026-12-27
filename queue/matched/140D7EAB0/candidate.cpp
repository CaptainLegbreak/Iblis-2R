// The Debug build's source for this function (Iblis-2R-Debug 0x1441BEB10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "malloc.h"
struct Object_1441B8370_5;
struct Object_1441C0020;
struct Object_1441BEB10;
struct Object_1441BEB10_1;
struct Object_1441BEB10_2;
struct Object_1441BEB10_3;
struct Object_1441BEB10_4;
struct Object_1441BEB10_5;
struct Object_1441BEB10_6;
struct Object_1441BEB10_7;
struct Object_1441BEB10_8;
struct Object_1441BEB10
{
    void* p00;                          // 0x00
    char _unk0x08[0x24];
    int n2C;                            // 0x2C
    char _unk0x30[0x4];
    int n34;                            // 0x34
    char _unk0x38[0x18];
    void* p50;                          // 0x50
};
struct Object_1441BEB10_1
{
    void* p00;                          // 0x00
    char _unk0x08[0x68];
    void* p70;                          // 0x70
};
struct Object_1441BEB10_2
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    char _unk0x08[0x18];
    void* p20;                          // 0x20
};
struct Object_1441BEB10_3
{
    int n00;                            // 0x00
    int a04[256];
    int a404[16];
    int a444[16];
    int n484;                           // 0x484
    int a488[256];
    int a888[1];
};
struct Object_1441BEB10_4
{
    char _unk0x00[0x8];
    long long a08[3];
    void* p20;                          // 0x20
    void* p28;                          // 0x28
};
struct Object_1441BEB10_5
{
    char _unk0x00[0x28];
    void* p28;                          // 0x28
};
struct Object_1441BEB10_6
{
    char _unk0x00[0x520];
    int a520[192];
    int a820[1];
};
struct Object_1441BEB10_7
{
    char _unk0x00[0x38];
    void* p38;                          // 0x38
};
struct Object_1441BEB10_8
{
    char _unk0x00[0x30];
    void* p30;                          // 0x30
};

extern Object_1441B8370_5* g_00000001415CDAD0[];   // 0x00000001415CDAD0
extern "C" void* memset(void*, int, unsigned long long);
void sub_0000000140D7C460(Object_1441C0020*, void*, void*);   // 0x0000000140D7C460

// 0x0000000140D7EAB0
int sub_0000000140D7EAB0(void* pArg1, Object_1441BEB10* pArg2, void* pArg3)
{
    Object_1441BEB10_1* pLocal1 = (Object_1441BEB10_1*)pArg2->p50;
    Object_1441BEB10_2* pLocal2 = (Object_1441BEB10_2*)pLocal1->p00;
    Object_1441BEB10_6* pLocal3 = (Object_1441BEB10_6*)pLocal2->p20;
    Object_1441BEB10_4* pLocal4 = (Object_1441BEB10_4*)pLocal1->p70;
    Object_1441BEB10_3* pLocal5 = (Object_1441BEB10_3*)pArg3;
    pArg2->n34 = ((int*)pLocal3)[pArg2->n2C];
    int nLocal6 = pArg2->n34;
    void* pLocal7 = _alloca((long long)pLocal2->n04 << 3);
    void* pLocal8 = _alloca((long long)pLocal2->n04 << 2);
    void* pLocal9 = _alloca((long long)pLocal2->n04 << 2);
    void* pLocal10 = _alloca((long long)pLocal2->n04 << 3);
    int nLocal11 = 0;
    for (; nLocal11 < pLocal2->n04; ++nLocal11)
    {
        int nLocal12 = pLocal5->a04[nLocal11];
        ((long long*)pLocal10)[nLocal11] = (long long)((void* (*)(void*, void*, void*))((Object_1441BEB10_5*)((long long*)((void*)""))[pLocal3->a520[pLocal5->a404[nLocal12]]])->p28)(pArg1, pArg2, (void*)((long long*)pLocal4->p20)[pLocal5->a404[nLocal12]]);
        if (((long long*)pLocal10)[nLocal11])
        {
            ((int*)pLocal9)[nLocal11] = 1;
        }
        else
        {
            ((int*)pLocal9)[nLocal11] = 0;
        }
        memset((void*)((long long*)pArg2->p00)[nLocal11], 0, (unsigned long long)((long long)nLocal6 << 2) / 2);
    }
    nLocal11 = 0;
    for (; nLocal11 < pLocal5->n484; ++nLocal11)
    {
        if (((int*)pLocal9)[pLocal5->a488[nLocal11]] || ((int*)pLocal9)[pLocal5->a888[nLocal11]])
        {
            ((int*)pLocal9)[pLocal5->a488[nLocal11]] = 1;
            ((int*)pLocal9)[pLocal5->a888[nLocal11]] = 1;
        }
    }
    nLocal11 = 0;
    int nLocal14;
    for (; nLocal11 < pLocal5->n00; ++nLocal11)
    {
        int nLocal13 = 0;
        nLocal14 = 0;
        for (; nLocal14 < pLocal2->n04; ++nLocal14)
        {
            if (pLocal5->a04[nLocal14] == nLocal11)
            {
                if (((int*)pLocal9)[nLocal14])
                {
                    ((int*)pLocal8)[nLocal13] = 1;
                }
                else
                {
                    ((int*)pLocal8)[nLocal13] = 0;
                }
                ((long long*)pLocal7)[nLocal13] = ((long long*)pArg2->p00)[nLocal14];
                ++nLocal13;
            }
        }
        ((void (*)(void*, void*, void*, void*, void*, int))((Object_1441BEB10_7*)((long long*)g_00000001415CDAD0)[pLocal3->a820[pLocal5->a444[nLocal11]]])->p38)(pArg1, pArg2, (void*)((long long*)pLocal4->p28)[pLocal5->a444[nLocal11]], pLocal7, pLocal8, nLocal13);
    }
    nLocal11 = pLocal5->n484 - 1;
    for (; nLocal11 >= 0; --nLocal11)
    {
        void* pLocal15 = (void*)((long long*)pArg2->p00)[pLocal5->a488[nLocal11]];
        void* pLocal16 = (void*)((long long*)pArg2->p00)[pLocal5->a888[nLocal11]];
        nLocal14 = 0;
        for (; nLocal14 < nLocal6 / 2; ++nLocal14)
        {
            float fLocal17 = ((float*)pLocal15)[nLocal14];
            float fLocal18 = ((float*)pLocal16)[nLocal14];
            if (fLocal17 > 0.0f)
            {
                if (fLocal18 > 0.0f)
                {
                    ((float*)pLocal15)[nLocal14] = fLocal17;
                    ((float*)pLocal16)[nLocal14] = fLocal17 - fLocal18;
                }
                else
                {
                    ((float*)pLocal16)[nLocal14] = fLocal17;
                    ((float*)pLocal15)[nLocal14] = fLocal17 + fLocal18;
                }
            }
            else
            {
                if (fLocal18 > 0.0f)
                {
                    ((float*)pLocal15)[nLocal14] = fLocal17;
                    ((float*)pLocal16)[nLocal14] = fLocal17 + fLocal18;
                }
                else
                {
                    ((float*)pLocal16)[nLocal14] = fLocal17;
                    ((float*)pLocal15)[nLocal14] = fLocal17 - fLocal18;
                }
            }
        }
    }
    nLocal11 = 0;
    for (; nLocal11 < pLocal2->n04; ++nLocal11)
    {
        void* pLocal19 = (void*)((long long*)pArg2->p00)[nLocal11];
        int nLocal20 = pLocal5->a04[nLocal11];
        ((void (*)(void*, void*, void*, void*, void*))((Object_1441BEB10_8*)((long long*)((void*)""))[pLocal3->a520[pLocal5->a404[nLocal20]]])->p30)(pArg1, pArg2, (void*)((long long*)pLocal4->p20)[pLocal5->a404[nLocal20]], (void*)((long long*)pLocal10)[nLocal11], pLocal19);
    }
    nLocal11 = 0;
    for (; nLocal11 < pLocal2->n04; ++nLocal11)
    {
        void* pLocal21 = (void*)((long long*)pArg2->p00)[nLocal11];
        sub_0000000140D7C460((Object_1441C0020*)((long long*)((void*)pLocal4->a08[pArg2->n2C]))[0], pLocal21, pLocal21);
    }
    return 0;
}
