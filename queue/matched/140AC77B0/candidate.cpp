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
// The Debug build's source for this function (Iblis-2R-Debug 0x143580860) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143534490 {
namespace cas {
static __forceinline long long Ask_sub_0000000140B4BD10(char* a0, unsigned long long a1, const unsigned char* a2, unsigned long long a3) { return (long long)::Known_140B4BD10::Call(a0, a1, a2, a3); }
}

static __forceinline void sub_0000000143534490(void* p0, void* p1, void* p2)
{
    cas::Ask_sub_0000000140B4BD10((char*)p0, (unsigned long long)p1, (const unsigned char*)p2, 16);
}

}
namespace dbg_143533E00 {
struct Object_143533B50;
struct Object_143533B50
{
    unsigned char n00;                      // 0x00
};

static __forceinline void* sub_0000000143534490(void* a0, void* a1, void* a2) { dbg_143534490::sub_0000000143534490((void*)a0, (void*)a1, (void*)a2); return (void*)0; }

static __forceinline void* sub_0000000143533E00(void* pArg1, void* pArg2, Object_143533B50* pArg3)
{
    return sub_0000000143534490(pArg1, pArg2, &pArg3->n00);
}

}
namespace dbg_14355BE40 {
static __forceinline void* sub_0000000143533E00(void* a0, void* a1, void* a2) { return (void*)dbg_143533E00::sub_0000000143533E00((void*)a0, (void*)a1, (dbg_143533E00::Object_143533B50*)a2); }

static __forceinline void* sub_000000014355BE40(void* pArg1, void* pArg2)
{
    return sub_0000000143533E00(pArg1, (void*)33, pArg2);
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
    char _unk0x00[0x10];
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
namespace dbg_14357FE00 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14357FE00;
struct Object_14357FE00_1;
struct Object_14357FE00_1
{
    unsigned char n00;                      // 0x00
};
struct Object_14357FE00
{
    char _unk0x00[0x10];
};

static __forceinline bool sub_0000000140FB2D00(void* a0, void* a1, void* a2) { return dbg_140FB2D00::sub_0000000140FB2D00((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2); }
static __forceinline void sub_000000014356B010(void* a0, void* a1, void* a2) { dbg_14356B010::sub_000000014356B010((dbg_14356B010::Object_14356B010_1*)a0, (void*)a1, (void*)a2); }

static __forceinline bool sub_000000014357FE00(Object_14357FE00_1* pArg1, unsigned char nArg2, void* pArg3, int nArg4)
{
    BC_ASSERT_TEXT((unsigned long long)(unsigned int)nArg2 <= 16, "eKeySize <= sizeof(tactKey::data)");
    Object_14357FE00 tLocal1;
    sub_000000014356B010(&tLocal1, pArg3, (void*)(unsigned long long)(unsigned int)nArg4);
    return sub_0000000140FB2D00(&pArg1->n00, &tLocal1, (void*)(unsigned long long)(unsigned int)nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1435CBAA0 {
struct Object_1435CBAA0;
struct Object_1435CBAA0
{
    char c00;                               // 0x00
    char _unk0x01[0x9];
};

void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

static __forceinline unsigned char sub_00000001435CBAA0(Object_1435CBAA0* pArg1, unsigned int nArg2, int* pArg3)
{
    if (nArg2 < 12)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\codec_encryption.cpp", 83, (char const*)"Failed to read encryption header size: buffer too small to contain header. Expected at least %u bytes, but got %u", 12, nArg2);
        return 8;
    }
    Object_1435CBAA0* pLocal1 = pArg1;
    if ((unsigned char)pLocal1->c00 != 69)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\codec_encryption.cpp", 92, (char const*)"Failed to read encryption header size: invalid encryption codec '%c'. Expected '%c'", pLocal1->c00, 69);
        return 8;
    }
    ++pLocal1;
    char cLocal2 = pLocal1->c00;
    if ((unsigned int)(unsigned char)cLocal2 > 8)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\codec_encryption.cpp", 102, (char const*)"Failed to read encryption header size: IV length is invalid. Expected <= %u bytes, but got %u", 8, (unsigned char)cLocal2);
        return 8;
    }
    *pArg3 = (unsigned char)cLocal2 + 12;
    return 0;
}
#undef LogRelease
}
namespace dbg_1435CC840 {
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

static __forceinline unsigned char sub_00000001435CC840(void* pArg1, unsigned int nArg2, char* pArg3, unsigned int nArg4, unsigned char nArg5)
{
    unsigned int nLocal1 = nArg5 ? 1 : 0;
    if (nArg4 < nLocal1)
        return 8;
    if (nArg2 < nArg4 - nLocal1)
        return 4;
    char* pLocal2 = pArg3;
    if (nArg5 && (unsigned char)pLocal2[0] != 78)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\codec_uncompressed.cpp", 49, (char const*)"Failed decode uncompressed: invalid uncompressed codec '%c'. Expected '%c'", pLocal2[0], 78);
        return 8;
    }
    memcpy(pArg1, (const void*)((long long)pLocal2 + (unsigned long long)nLocal1), nArg4 - nLocal1);
    return 0;
}
#undef LogRelease
}
namespace dbg_1435CCA90 {
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

static __forceinline unsigned char sub_00000001435CCA90(void* pArg1, int nArg2, void* pArg3, int nArg4)
{
    if (0 != 1)
        LogRelease((void*)"tact", 1, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\codec_lz4hc.cpp", 291, (void*)"Attempted to use lz4hc encoding without enabling.");
    return 5;
}
#undef LogRelease
}
enum class E8 : unsigned char {};
struct Object_14357FE00_1;
struct Object_1435CBAA0;
struct Object_143580860;
struct Object_143580860_1;
struct Object_143580860_2;
struct Object_143580860
{
    long long _unk0x00[5];
};
struct Object_143580860_1
{
    unsigned char n00;                  // 0x00
};
struct Object_143580860_2
{
    char n00;                           // 0x00
};

static __forceinline void* sub_000000014355BE40(void* a0, void* a1) { return (void*)dbg_14355BE40::sub_000000014355BE40((void*)a0, (void*)a1); }
static __forceinline bool sub_000000014357FE00(Object_14357FE00_1* a0, unsigned char a1, void* a2, int a3) { return dbg_14357FE00::sub_000000014357FE00((dbg_14357FE00::Object_14357FE00_1*)a0, (unsigned char)a1, (void*)a2, a3); }
static __forceinline unsigned char sub_00000001435CBAA0(Object_1435CBAA0* a0, unsigned int a1, int* a2) { return (unsigned char)dbg_1435CBAA0::sub_00000001435CBAA0((dbg_1435CBAA0::Object_1435CBAA0*)a0, (unsigned int)a1, (int*)a2); }
bool sub_0000000140AD7D70(void*, int, int, int, void*, void*);   // 0x0000000140AD7D70
static __forceinline unsigned char sub_00000001435CC840(void* a0, unsigned int a1, char* a2, unsigned int a3, unsigned char a4) { return (unsigned char)dbg_1435CC840::sub_00000001435CC840((void*)a0, (unsigned int)a1, (char*)a2, (unsigned int)a3, (unsigned char)a4); }
static __forceinline unsigned char sub_00000001435CCA90(void* a0, int a1, void* a2, int a3, unsigned char a4, unsigned char a5, void* a6) { return (unsigned char)dbg_1435CCA90::sub_00000001435CCA90((void*)a0, a1, (void*)a2, a3); }
bool sub_0000000140AD8660(void*, int, void*, int, unsigned char, unsigned char, void*);   // 0x0000000140AD8660
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AC77B0
unsigned char sub_0000000140AC77B0(void* pArg1, int nArg2, Object_143580860_1* pArg3, int nArg4, int nArg5, void* pArg6, unsigned char nArg7, unsigned char nArg8, void* pArg9, void* pArg10, unsigned char nArg11, void* pArg12, void* pArg13)
{
    if (nArg11 && !sub_000000014357FE00((Object_14357FE00_1*)pArg6, nArg7, pArg3, nArg4))
    {
        Object_143580860 tLocal1;
        sub_000000014355BE40(&tLocal1, pArg6);
        if (true)
        {
            LogRelease("tact", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\decoding.cpp", 396, "Failed decode block (%u): hash verification failed using e-key %s", nArg5, &tLocal1);
        }
        return 8;
    }
    char nLocal2 = (char)pArg3->n00;
    switch (nLocal2)
    {
    case 78:
        return sub_00000001435CC840(pArg1, nArg2, (char*)pArg3, nArg4, 1);
    case 90:
        return (unsigned char)sub_0000000140AD8660(pArg1, nArg2, pArg3, nArg4, 1, nArg8, pArg13);
    case 52:
        return sub_00000001435CCA90(pArg1, nArg2, pArg3, nArg4, 1, nArg8, pArg12);
    case 69:
    {
        int nLocal3 = 0;
        E8 nLocal4 = (E8)sub_00000001435CBAA0((Object_1435CBAA0*)pArg3, nArg4, &nLocal3);
        if (nLocal4 != E8())
        {
            return (unsigned char)nLocal4;
        }
        nLocal4 = (E8)(unsigned char)sub_0000000140AD7D70(pArg3, nArg4, nArg4 - nLocal3, nArg5, pArg9, pArg10);
        if (nLocal4 != E8())
        {
            return (unsigned char)nLocal4;
        }
        Object_143580860_2* pLocal5 = (Object_143580860_2*)(&((char*)pArg3)[(unsigned int)nLocal3]);
        if ((unsigned char)pLocal5->n00 != 78 && (unsigned char)pLocal5->n00 != 90 && (unsigned char)pLocal5->n00 != 52)
        {
            if (true)
            {
                LogRelease("tact", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\decoding.cpp", 438, "Failed decode block (%u): invalid codec '%c' in decrypted block. Expected one of: '%c', '%c', or '%c'", nArg5, pLocal5->n00, 78, 90, 52);
            }
            return 8;
        }
        nLocal4 = (E8)(unsigned char)sub_0000000140AC77B0(pArg1, nArg2, (Object_143580860_1*)pLocal5, nArg4 - nLocal3, nArg5, pArg6, nArg7, nArg8, pArg9, pArg10, 0, pArg12, pArg13);
        return (unsigned char)nLocal4;
    }
    case 70:
        if (true)
        {
            LogRelease("tact", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\decoding.cpp", 462, "Failed decode block (%u): recursive block encoding is no longer supported", nArg5);
        }
        return 5;
    default:
        if (true)
        {
            LogRelease("tact", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\codec\\decoding.cpp", 469, "Failed decode block (%u): unknown block codec '%c'", nArg5, nLocal2);
        }
        return 8;
    }
}
