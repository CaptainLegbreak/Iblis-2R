#include <string.h>
#include <cstring>
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140A9F110
{

// MD5 over a buffer: init, update (0x140B51830), pad and finish, write the 16-byte digest.
struct HashState_140B51830
{
    unsigned long long nBits;        // +0x00
    unsigned int aState[4];          // +0x08
    unsigned int nBuffered;          // +0x18
    unsigned char aBlock[64];        // +0x1C
};

void sub_0000000140B515C0(HashState_140B51830* pState, const unsigned char* pBlock);   // 0x0000000140B515C0
void sub_0000000140B51830(HashState_140B51830* pState, const unsigned char* pData, unsigned long long nSize);   // 0x0000000140B51830

// 0x0000000140A9F110
static __declspec(noinline) void sub_0000000140A9F110(unsigned int* pDigest, const unsigned char* pData, unsigned long long nSize)
{
    HashState_140B51830 tState;
    tState.aState[0] = 0x67452301;
    tState.aState[1] = 0xEFCDAB89;
    tState.aState[2] = 0x98BADCFE;
    tState.aState[3] = 0x10325476;
    tState.nBuffered = 0;
    tState.nBits = 0;
    sub_0000000140B51830(&tState, pData, nSize);

    unsigned int nIndex = tState.nBuffered;
    tState.nBits += nIndex * 8;
    tState.aBlock[nIndex] = 0x80;
    ++tState.nBuffered;
    if (tState.nBuffered > 56)
    {
        while (tState.nBuffered < 64)
            tState.aBlock[tState.nBuffered++] = 0;
        sub_0000000140B515C0(&tState, tState.aBlock);
        tState.nBuffered = 0;
    }
    while (tState.nBuffered < 56)
        tState.aBlock[tState.nBuffered++] = 0;
    *(unsigned long long*)&tState.aBlock[56] = tState.nBits;
    sub_0000000140B515C0(&tState, tState.aBlock);
    pDigest[0] = tState.aState[0];
    pDigest[1] = tState.aState[1];
    pDigest[2] = tState.aState[2];
    pDigest[3] = tState.aState[3];
}

template<class A0, class A1, class A2> __forceinline void Call(A0&& a0, A1&& a1, A2&& a2)
{
    sub_0000000140A9F110((unsigned int*)a0, (const unsigned char*)a1, (unsigned long long)a2);
}
}
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140B4BD10
{

extern const char g_00000001415C32E8[];   // 0x00000001415C32E8

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140B4BD10
static __declspec(noinline) long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001415C32E8[pSource[i] >> 4];
            *pOut++ = g_00000001415C32E8[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}

template<class A0, class A1, class A2, class A3> __forceinline long long Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3)
{
    return sub_0000000140B4BD10((char*)a0, (unsigned long long)a1, (const unsigned char*)a2, (unsigned long long)a3);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1435DD940) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.


namespace dbg_1403361E0 {
static __forceinline void Call_memset(void* a0, void* a1, void* a2) { memset((void*)a0, (int)(unsigned long long)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline void sub_00000001403361E0(void* dst, void* count)
{
    Call_memset(dst, nullptr, count);
}

}
namespace dbg_140FB2D00 {
extern "C" int memcmp(const void*, const void*, unsigned long long);

static __forceinline bool sub_0000000140FB2D00(void* pArg1, void* pArg2, unsigned long long nArg3)
{
    return !memcmp(pArg1, pArg2, nArg3);
}

}
namespace dbg_14356B010 {
struct Object_14356B010;
struct Object_14356B010_1;
struct Object_14356B010_1
{
    unsigned char n00;                      // 0x00
};
struct Object_14356B010
{
    void* _unk0x00[2];
};

static __forceinline void Ask_sub_0000000140A9F110(unsigned int* a0, unsigned char const* a1, unsigned long long a2) { ::Known_140A9F110::Call(a0, a1, a2); }
static __forceinline void Call_sub_0000000140A9F110(void* a0, void* a1, void* a2) { Ask_sub_0000000140A9F110((unsigned int*)a0, (unsigned char const*)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline void sub_000000014356B010(Object_14356B010_1* pArg1, void* pArg2, void* pArg3)
{
    Object_14356B010 tLocal1;
    Call_sub_0000000140A9F110(&tLocal1, pArg2, pArg3);
    memcpy(&pArg1->n00, (const void*)(&tLocal1), 16);
}

}
namespace dbg_1435E0740 {
namespace cas {
static __forceinline long long Ask_sub_0000000140B4BD10(char* a0, unsigned long long a1, unsigned char const* a2, unsigned long long a3) { return (long long)::Known_140B4BD10::Call(a0, a1, a2, a3); }
}

static __forceinline void* sub_00000001435E0740(void* pArg1, void* pArg2)
{
    return (void*)cas::Ask_sub_0000000140B4BD10((char*)pArg1, 17, (unsigned char const*)pArg2, 8);
}

}
namespace dbg_1435E0780 {
namespace cas {
static __forceinline long long Ask_sub_0000000140B4BD10(char* a0, unsigned long long a1, unsigned char const* a2, unsigned long long a3) { return (long long)::Known_140B4BD10::Call(a0, a1, a2, a3); }
}

static __forceinline void* sub_00000001435E0780(void* pArg1, void* pArg2, void* pArg3)
{
    return (void*)cas::Ask_sub_0000000140B4BD10((char*)pArg1, 17, (unsigned char const*)pArg2, (unsigned long long)pArg3);
}

}
struct Object_1435DD940;
struct Object_1435DD940_1;
struct Object_1435DD940_2;
struct Object_1435DD940_3;
struct Object_1435DD940_4;
struct Object_1435DD940_4
{
    char _unk0x00[0x18];
};
struct Object_1435DD940_3
{
    char _unk0x00[0x18];
};
struct Object_1435DD940_2
{
    void* _unk0x00[2];
};
struct Object_1435DD940_1
{
    char _unk0x00[0x18];
    unsigned char n18;                      // 0x18
    char _unk0x19[0x2];
    unsigned char n1B;                      // 0x1B
    unsigned char n1C;                      // 0x1C
    unsigned char n1D;                      // 0x1D
    unsigned char n1E;                      // 0x1E
    unsigned char n1F;                      // 0x1F
    int n20;                                // 0x20
    unsigned char n24;                      // 0x24
    char _unk0x25[0x7];
    unsigned int n2C;                       // 0x2C
    unsigned int n30;                                // 0x30
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
};
struct Object_1435DD940
{
    char _unk0x00[0x8];
};

static __forceinline void* sub_00000001403361E0(void* a0, void* a1) { dbg_1403361E0::sub_00000001403361E0((void*)a0, (void*)a1); return (void*)0; }
static __forceinline bool sub_0000000140FB2D00(void* a0, void* a1, void* a2) { return dbg_140FB2D00::sub_0000000140FB2D00((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2); }
static __forceinline void sub_000000014356B010(void* a0, void* a1, void* a2) { dbg_14356B010::sub_000000014356B010((dbg_14356B010::Object_14356B010_1*)a0, (void*)a1, (void*)a2); }
static __forceinline void* sub_00000001435E0740(void* a0, void* a1) { return (void*)dbg_1435E0740::sub_00000001435E0740((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001435E0780(void* a0, void* a1, void* a2) { return (void*)dbg_1435E0780::sub_00000001435E0780((void*)a0, (void*)a1, (void*)a2); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140ADD6B0
unsigned char sub_0000000140ADD6B0(Object_1435DD940_1* pArg1)
{
    Object_1435DD940 tLocal1;
    memcpy(&tLocal1, (const void*)(&pArg1->n24), 8);
    sub_00000001403361E0(&pArg1->n24, (void*)8);
    Object_1435DD940_2 tLocal2;
    sub_000000014356B010(&tLocal2, &pArg1->n18, (void*)20);
    if (!sub_0000000140FB2D00(&tLocal1, &tLocal2, (void*)8))
    {
        Object_1435DD940_3 tLocal3;
        sub_00000001435E0740(&tLocal3, &tLocal1);
        Object_1435DD940_4 tLocal4;
        sub_00000001435E0780(&tLocal4, &tLocal2, (void*)8);
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index.cpp", 878, (char const*)"CDN Index footer failed hash verification. Expected %s, but got %s", &tLocal3, &tLocal4);
        return 8;
    }
    memcpy(&pArg1->n24, (const void*)(&tLocal1), 8);
    if ((unsigned int)pArg1->n18 > 1)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index.cpp", 890, (char const*)"Unsupported CDN index version: %u. This client only supports versions <= %u", pArg1->n18, 1);
        return 8;
    }
    if ((unsigned int)pArg1->n1F > 16)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index.cpp", 897, (char const*)"Unsupported CDN index hash size: %u. This client only supports a hash size <= %u", pArg1->n1F, 16);
        return 8;
    }
    if (pArg1->n20 == 0)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index.cpp", 903, (char const*)"CDN Index is empty.");
        return 8;
    }
    pArg1->n2C = pArg1->n1B * 0x400;
    pArg1->n30 = pArg1->n1E + pArg1->n1C + pArg1->n1D;
    if (pArg1->n2C == 0 || pArg1->n30 == 0)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\download\\cdn_index.cpp", 912, (char const*)"CDN Index footer invalid. Block size (%u) or element size (%u) is zero.", pArg1->n2C, pArg1->n30);
        return 8;
    }
    pArg1->n34 = pArg1->n2C / pArg1->n30;
    pArg1->n38 = (unsigned int)(pArg1->n20 + pArg1->n34 - 1) / pArg1->n34;
    pArg1->n3C = pArg1->n38 * pArg1->n1E;
    pArg1->n40 = pArg1->n38 * pArg1->n1F;
    return 0;
}
