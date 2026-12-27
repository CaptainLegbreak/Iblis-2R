#include <cstring>
namespace Known_140B56430
{

// Counts the decimal digits of an unsigned 64-bit value (values of 10^16 and up count as 17).

// 0x0000000140B56430
static __declspec(noinline) int sub_0000000140B56430(unsigned long long nValue)
{
    if (nValue >= 10000000000000000ULL) return 17;
    if (nValue >= 1000000000000000ULL) return 16;
    if (nValue >= 100000000000000ULL) return 15;
    if (nValue >= 10000000000000ULL) return 14;
    if (nValue >= 1000000000000ULL) return 13;
    if (nValue >= 100000000000ULL) return 12;
    if (nValue >= 10000000000ULL) return 11;
    if (nValue >= 1000000000ULL) return 10;
    if (nValue >= 100000000ULL) return 9;
    if (nValue >= 10000000ULL) return 8;
    if (nValue >= 1000000ULL) return 7;
    if (nValue >= 100000ULL) return 6;
    if (nValue >= 10000ULL) return 5;
    if (nValue >= 1000ULL) return 4;
    if (nValue >= 100ULL) return 3;
    return nValue < 10 ? 1 : 2;
}

template<class A0> __forceinline int Call(A0&& a0)
{
    return sub_0000000140B56430((unsigned long long)a0);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1437C0B90) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1437BF690 {
static __forceinline void* sub_00000001437BF690(double d)
{
    void* bits = nullptr;
    memcpy(&bits, (const void*)(&d), 8);
    return bits;
}

}
namespace dbg_1437BF790 {
static __forceinline void* sub_00000001437BF790(unsigned long long x)
{
    return (void*)(x / 10);
}

}
namespace dbg_1437C0AD0 {
struct floating_decimal_64;
struct floating_decimal_64
{
    void* mantissa;                         // 0x00
    int exponent;                           // 0x08
};

static __forceinline bool d2d_small_int(void* ieeeMantissa, int ieeeExponent, floating_decimal_64* v)
{
    unsigned long long nLocal1 = (long long)ieeeMantissa | 0x10000000000000LL;
    int e2 = ieeeExponent - 0x433;
    if (e2 > 0)
    {
        return false;
    }
    if (e2 < -52)
    {
        return false;
    }
    unsigned long long mask = (1ULL << -e2) - 1;
    void* fraction = (void*)(nLocal1 & mask);
    if (fraction)
    {
        return false;
    }
    v->mantissa = (void*)(nLocal1 >> -e2);
    v->exponent = 0;
    return true;
}

}
namespace dbg_1437C16A0 {
static __forceinline unsigned short sub_00000001437C16A0(void* pArg1)
{
    return 18;
}

}
struct floating_decimal_64;
struct Object_1437C0B90;
struct Object_1437C0B90_1;
struct Object_1437C0B90_2;
struct Object_1437C0B90
{
    unsigned long long n00;                 // 0x00
};
struct Object_1437C0B90_1
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    char _unk0x0C[0x4];
};
struct Object_1437C0B90_2
{
    long long _unk0x00[2];
};

extern char g_00000001482730B0[];   // 0x00000001415C5EF0
extern char g_0000000148273140[];   // 0x00000001415C5E60
static __forceinline void* sub_00000001437BF690(double a0) { return (void*)dbg_1437BF690::sub_00000001437BF690(a0); }
static __forceinline void* sub_00000001437BF790(unsigned long long a0) { return (void*)dbg_1437BF790::sub_00000001437BF790((unsigned long long)a0); }
static __forceinline int Ask_sub_0000000140B56430(unsigned long long a0) { return (int)::Known_140B56430::Call(a0); }
static __forceinline int Call_sub_0000000140B56430(void* a0) { return (int)Ask_sub_0000000140B56430((unsigned long long)(unsigned long long)a0); }
Object_1437C0B90_2 sub_0000000140B56550(void*, int);   // 0x0000000140B56550
static __forceinline bool d2d_small_int(void* a0, int a1, floating_decimal_64* a2) { return dbg_1437C0AD0::d2d_small_int((void*)a0, a1, (dbg_1437C0AD0::floating_decimal_64*)a2); }
static __forceinline int sub_00000001437C16A0(void* a0) { return (int)dbg_1437C16A0::sub_00000001437C16A0((void*)a0); }
#define _wassert(...) ((void)0)

// 0x0000000140B56B50
int sub_0000000140B56B50(double fArg1, Object_1437C0B90* pArg2, int nArg3)
{
    void* pLocal1 = sub_00000001437BF690(fArg1);
    void* pLocal2 = (void*)((long long)pLocal1 & 0xFFFFFFFFFFFFFLL);
    int nLocal3 = (int)((unsigned long long)pLocal1 >> 52 & 0x7FF);
    if (!nLocal3 && !pLocal2)
    {
        pArg2->n00 = 0;
        return 0;
    }
    Object_1437C0B90_1 tLocal5;
    unsigned char nLocal4 = (unsigned char)d2d_small_int(pLocal2, nLocal3, (floating_decimal_64*)(&tLocal5));
    if (nLocal4)
    {
        for (;;)
        {
            void* pLocal6 = sub_00000001437BF790((unsigned long long)tLocal5.p00);
            int nLocal7 = *(int*)((char*)&tLocal5 + 0) - *(int*)((char*)&pLocal6 + 0) * 10;
            if (nLocal7)
            {
                break;
            }
            tLocal5.p00 = pLocal6;
            ++tLocal5.n08;
        }
    }
    else
    {
        *(Object_1437C0B90_2*)(&tLocal5) = sub_0000000140B56550(pLocal2, nLocal3);
    }
    pArg2->n00 = (unsigned long long)tLocal5.p00;
    int nLocal8 = tLocal5.n08;
    int nLocal9 = Call_sub_0000000140B56430(tLocal5.p00);
    nLocal8 = nLocal8 + nLocal9 - 1;
    if (nLocal9 < nArg3)
    {
        pArg2->n00 *= ((long long*)g_0000000148273140)[nArg3 - nLocal9];
    }
    else
    {
        if (nLocal9 > nArg3)
        {
            int nLocal10 = nLocal9 - nArg3 - 1;
            if (nLocal10 < sub_00000001437C16A0(g_0000000148273140))
            {
                nLocal10 >= 0 || (_wassert(L"index >= 0", L"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bc\\0.13.9\\src\\ryu\\d2s.cpp", 742), 0);
                pArg2->n00 = pArg2->n00 / (unsigned long long)((long long*)g_0000000148273140)[(long long)nLocal10];
                unsigned char nLocal12 = (unsigned char)(pArg2->n00 % 10);
                pArg2->n00 = pArg2->n00 / 10;
                if (nLocal12 >= 5 && (nLocal8 < 308 || pArg2->n00 < (unsigned long long)((long long*)g_00000001482730B0)[nArg3 - 1]))
                {
                    (unsigned long long)((long long*)g_0000000148273140)[nArg3] / 10 <= pArg2->n00 && pArg2->n00 < (unsigned long long)((long long*)g_0000000148273140)[nArg3] || (_wassert(L"s_tens[digits] / 10 <= mantissa && mantissa < s_tens[digits]", L"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\bc\\0.13.9\\src\\ryu\\d2s.cpp", 749), 0);
                    ++pArg2->n00;
                    if (nArg3 && pArg2->n00 == ((long long*)g_0000000148273140)[nArg3])
                    {
                        pArg2->n00 = pArg2->n00 / 10;
                        ++nLocal8;
                    }
                }
            }
            else
            {
                pArg2->n00 = 0;
            }
        }
    }
    return nLocal8;
}
