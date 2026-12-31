#include <cstring>
#include <string.h>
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
namespace Known_140AC44C0
{

extern const char g_000000014168B830[];   // 0x000000014168B830
extern const char g_000000014168B7E8[];   // 0x000000014168B7E8
extern const char g_000000014168B7D0[];   // 0x000000014168B7D0

struct View_140AC44C0
{
    const void* pVtbl;                      // 0x00
    void* pTarget;                          // 0x08
};

bool sub_0000000140AD4260(View_140AC44C0* pView, void* pData, int nSize);   // 0x0000000140AD4260

struct Object_140AC44C0
{
    char unk0x00[0x79];
    unsigned char nKind;                    // 0x79
    char unk0x7A[0x80 - 0x7A];
    void* pFirst;                           // 0x80
    void* pSecond;                          // 0x88
    void* pThird;                           // 0x90
    char unk0x98[0xA8 - 0x98];
    void* pData;                            // 0xA8
    int nSize;                              // 0xB0
};

// Wraps the target that matches the object's kind (1-3) in a view of the matching type and passes it with
// the object's data to 0x140AD4260; false for any other kind.
// 0x0000000140AC44C0
static __declspec(noinline) bool sub_0000000140AC44C0(Object_140AC44C0* pThis)
{
    unsigned char nKind = pThis->nKind;
    if (nKind == 1)
    {
        View_140AC44C0 tView = { g_000000014168B830, pThis->pFirst };
        return sub_0000000140AD4260(&tView, pThis->pData, pThis->nSize);
    }
    if (nKind == 2)
    {
        View_140AC44C0 tView = { g_000000014168B7E8, pThis->pSecond };
        return sub_0000000140AD4260(&tView, pThis->pData, pThis->nSize);
    }
    if (nKind == 3)
    {
        View_140AC44C0 tView = { g_000000014168B7D0, pThis->pThird };
        return sub_0000000140AD4260(&tView, pThis->pData, pThis->nSize);
    }
    return false;
}

template<class A0> __forceinline bool Call(A0&& a0)
{
    return sub_0000000140AC44C0((Object_140AC44C0*)a0);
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
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140ACD610
{

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140ACD610
{
    unsigned int nKey;   // 0x00
    char pad04[0x4];
    void* pValue;        // 0x08
};

struct HashMap_140ACD610
{
    unsigned int* pBuckets;         // 0x00
    Entry_140ACD610* pEntries;      // 0x08
    unsigned int* pNext;            // 0x10
    char pad18[0x20 - 0x18];
    unsigned int nBucketCount;      // 0x20
};

struct Owner_140ACD610
{
    char pad00[0x60];
    HashMap_140ACD610 tMap;         // 0x60
    char pad88[0x160 - 0x88];
    void* pLock;                    // 0x160
};

struct Backoff_140ACDD30;
void sub_0000000140ACDD30(Backoff_140ACDD30* pThis, double dScale);   // 0x0000000140ACDD30

// Looks the key up in the hash map (murmur3 finalizer hash, chained through index lists) and returns its entry.
inline Entry_140ACD610* Find_140ACD610(HashMap_140ACD610* pMap, const unsigned int* pKey)
{
    unsigned int nKey = *pKey;
    unsigned int nHash = nKey;
    nHash ^= nHash >> 16;
    nHash *= 0x85EBCA6B;
    nHash ^= nHash >> 13;
    nHash *= 0xC2B2AE35;
    unsigned long long nSlot = (unsigned long long)nHash ^ (nHash >> 16);
    if (!pMap->pBuckets)
    {
        return 0;
    }
    unsigned int nIndex = pMap->pBuckets[nSlot & (pMap->nBucketCount - 1)];
    while (nIndex != 0xFFFFFFFF)
    {
        if (pMap->pEntries[nIndex].nKey == nKey)
            break;
        nIndex = pMap->pNext[nIndex];
    }
    if (nIndex == 0xFFFFFFFF)
        return 0;
    return pMap->pEntries + nIndex;
}

struct LockGuard_140ACD610
{
    _RTL_SRWLOCK* pLock;
    explicit LockGuard_140ACD610(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    ~LockGuard_140ACD610() { ReleaseSRWLockExclusive(pLock); }
};

// 0x0000000140ACD610
static __declspec(noinline) void sub_0000000140ACD610(Owner_140ACD610* pThis, unsigned int nKey)
{
    LockGuard_140ACD610 tGuard(reinterpret_cast<_RTL_SRWLOCK*>(&pThis->pLock));
    Entry_140ACD610* pEntry = Find_140ACD610(&pThis->tMap, &nKey);
    if (pEntry)
        sub_0000000140ACDD30((Backoff_140ACDD30*)pEntry->pValue, 5.0);
}

template<class A0, class A1> __forceinline void Call(A0&& a0, A1&& a1)
{
    sub_0000000140ACD610((Owner_140ACD610*)a0, (unsigned int)a1);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x1435A9F60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140FB2D00 {
extern "C" int memcmp(const void*, const void*, unsigned long long);

static __forceinline bool sub_0000000140FB2D00(void* pArg1, void* pArg2, unsigned long long nArg3)
{
    return !memcmp(pArg1, pArg2, nArg3);
}

}
namespace dbg_1434DC4C0 {
struct Object_1434DC4C0;
struct Object_1434DC4C0_1;
struct Object_1434DC4C0_1
{
    unsigned char n00;                      // 0x00
};
struct Object_1434DC4C0
{
    unsigned char n00;                      // 0x00
};

static __forceinline bool sub_0000000140FB2D00(void* a0, void* a1, void* a2) { return dbg_140FB2D00::sub_0000000140FB2D00((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline bool sub_00000001434DC4C0(Object_1434DC4C0* pArg1, Object_1434DC4C0_1* pArg2)
{
    return sub_0000000140FB2D00(&pArg1->n00, &pArg2->n00, (void*)16);
}

}
namespace dbg_1434DC690 {
static __forceinline bool sub_00000001434DC4C0(void* a0, void* a1) { return dbg_1434DC4C0::sub_00000001434DC4C0((dbg_1434DC4C0::Object_1434DC4C0*)a0, (dbg_1434DC4C0::Object_1434DC4C0_1*)a1); }

static __forceinline bool sub_00000001434DC690(void* pArg1, void* pArg2)
{
    return !sub_00000001434DC4C0(pArg1, pArg2);
}

}
namespace dbg_1434E4CA0 {
struct Object_1434E4CA0;
struct Object_1434E4CA0
{
    char _unk0x00[0x10];
};

static __forceinline void Ask_sub_0000000140A9F110(unsigned int* a0, unsigned char const* a1, unsigned long long a2) { ::Known_140A9F110::Call(a0, a1, a2); }
static __forceinline void Call_sub_0000000140A9F110(void* a0, void* a1, void* a2) { Ask_sub_0000000140A9F110((unsigned int*)a0, (unsigned char const*)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline void sub_00000001434E4CA0(void* pArg1, void* pArg2, void* pArg3)
{
    Object_1434E4CA0 tLocal1;
    Call_sub_0000000140A9F110(&tLocal1, pArg2, pArg3);
    memcpy(pArg1, (const void*)(&tLocal1), 16);
}

}
namespace dbg_143507050 {
static __forceinline long long sub_0000000143507050(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_14352CA50 {
#define BC_VERIFIED(expr, text) ((bool)(expr))
#define BC_ASSERT(...) ((void)0)
struct VerifySite
{
    const char* szFile;
    int nLine;
    const char* szMessage;
    const char* szTitle;
    const char* szExpression;
    unsigned char nKind;
};

struct Object_14352CA50;
struct Object_14352CA50
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

unsigned char sub_0000000140ABA020(void*, void*);   // 0x0000000140ABA020
// iblis: differs the debug build's source gives it this prototype
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

static __forceinline unsigned char sub_000000014352CA50(Object_14352CA50* tact, void* pArg2, void* pArg3)
{
    if (!BC_VERIFIED(tact, "tact"))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\instance.cpp", 744, (char const*)"Unable to get the result of async op. Invalid tact instance.");
        return 3;
    }
    return sub_0000000140ABA020(&tact->n08, pArg2);
}
#undef BC_VERIFIED
#undef BC_ASSERT
#undef LogRelease
}
namespace dbg_143532BF0 {
struct Callback_B2CA70;
void sub_0000000140AB29D0(Callback_B2CA70*, char const*, void*, float);   // 0x0000000140AB29D0
static __forceinline void Ask_sub_0000000140AB29D0(Callback_B2CA70* a0, char const* a1, void* a2, float a3) { return sub_0000000140AB29D0(a0, a1, a2, a3); }
static __forceinline void Call_sub_0000000140AB29D0(void* a0, int a1, void* a2, void* a3, float a4) { Ask_sub_0000000140AB29D0((Callback_B2CA70*)a0, (char const*)a2, (void*)a3, a4); }

static __forceinline void sub_0000000143532BF0(void* pArg1, void* pArg2, void* pArg3, float fArg4)
{
    Call_sub_0000000140AB29D0(pArg1, 0, pArg2, pArg3, fArg4);
}

}
namespace dbg_143533950 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum class Byte : unsigned char {};

extern char const* g_0000000141C2D480[];   // 0x0000000141C2D480

static __forceinline void* tactResultString(unsigned char nArg1)
{
    BC_ASSERT_TEXT(Byte(nArg1) < Byte(19), "result < tactResult::_Count");
    return ((void**)g_0000000141C2D480)[(unsigned long long)(unsigned int)nArg1];
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_143537270 {
static __forceinline int sub_0000000143537270(char* pThis)
{
    return *(int*)(pThis + 16);
}

}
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
namespace dbg_14354D430 {
static __forceinline void* sub_0000000143533E00(void* a0, void* a1, void* a2) { return (void*)dbg_143533E00::sub_0000000143533E00((void*)a0, (void*)a1, (dbg_143533E00::Object_143533B50*)a2); }

static __forceinline void* sub_000000014354D430(void* pArg1, void* pArg2)
{
    return sub_0000000143533E00(pArg1, (void*)33, pArg2);
}

}
namespace dbg_14355F1B0 {
struct D2Record1407BC900Strc
{
    unsigned char pad0x00[0x10];        // 0x00
    void* nField;                       // 0x10
};

static __forceinline void** sub_000000014355F1B0(D2Record1407BC900Strc* pRecord)
{
    return &pRecord->nField;
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum class Byte : unsigned char {};
struct Object_1435A9F60;
struct Object_1435A9F60_1;
struct Object_1435A9F60_2;
struct Object_1435A9F60_3;
struct Object_1435A9F60_4;
struct Object_1435A9F60_4
{
    char _unk0x00[0x28];
};
struct Object_1435A9F60_3
{
    char _unk0x00[0x28];
};
struct Object_1435A9F60_2
{
    char _unk0x00[0x10];
};
struct Object_1435A9F60_1
{
    char _unk0x00[0x2A8];
    unsigned char n2A8;                     // 0x2A8
    char _unk0x2A9[0x1A7];
    unsigned char n450;                     // 0x450
};
struct Object_1435A9F60
{
    char _unk0x00[0x10];
    Object_1435A9F60_1* p10;                // 0x10
    char _unk0x18[0x28];
    unsigned char n40;                      // 0x40
    char _unk0x41[0x27];
    unsigned char n68;                      // 0x68
    char _unk0x69[0x37];
    unsigned char nA0;                      // 0xA0
    char _unk0xA1[0x1F];
    void* pC0;                              // 0xC0
    int nC8;                                // 0xC8
    unsigned int nCC;                       // 0xCC
};

extern void* g_0000000148227AC8;
static __forceinline bool sub_00000001434DC690(void* a0, void* a1) { return dbg_1434DC690::sub_00000001434DC690((void*)a0, (void*)a1); }
static __forceinline void sub_00000001434E4CA0(void* a0, void* a1, void* a2) { dbg_1434E4CA0::sub_00000001434E4CA0((void*)a0, (void*)a1, (void*)a2); }
static __forceinline void* sub_0000000143507050(void* a0) { return (void*)(unsigned long long)dbg_143507050::sub_0000000143507050((char*)a0); }
static __forceinline unsigned char sub_000000014352CA50(void* a0, void* a1, void* a2) { return (unsigned char)dbg_14352CA50::sub_000000014352CA50((dbg_14352CA50::Object_14352CA50*)a0, (void*)a1, (void*)a2); }
static __forceinline void sub_0000000143532BF0(void* a0, void* a1, void* a2, float a3) { dbg_143532BF0::sub_0000000143532BF0((void*)a0, (void*)a1, (void*)a2, a3); }
static __forceinline void* tactResultString(unsigned char a0) { return (void*)dbg_143533950::tactResultString((unsigned char)a0); }
static __forceinline int sub_0000000143537270(void* a0) { return dbg_143537270::sub_0000000143537270((char*)a0); }
static __forceinline void* sub_000000014354D430(void* a0, void* a1) { return (void*)dbg_14354D430::sub_000000014354D430((void*)a0, (void*)a1); }
static __forceinline void* sub_000000014355F1B0(void* a0) { return (void*)dbg_14355F1B0::sub_000000014355F1B0((dbg_14355F1B0::D2Record1407BC900Strc*)a0); }
struct Owner_140ACD610;
static __forceinline void Ask_sub_0000000140ACD610(Owner_140ACD610* a0, unsigned int a1) { ::Known_140ACD610::Call(a0, a1); }
static __forceinline void Call_sub_0000000140ACD610(void* a0, int a1) { Ask_sub_0000000140ACD610((Owner_140ACD610*)a0, (unsigned int)a1); }
struct Object_140AC44C0;
static __forceinline bool Ask_sub_0000000140AC44C0(Object_140AC44C0* a0) { return (bool)::Known_140AC44C0::Call(a0); }
static __forceinline bool Call_sub_0000000140AC44C0(void* a0) { return (bool)Ask_sub_0000000140AC44C0((Object_140AC44C0*)a0); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AC46C0
unsigned char sub_0000000140AC46C0(Object_1435A9F60* pArg1)
{
    BC_ASSERT_TEXT(Byte(pArg1->n40) == Byte(3), "tactAsyncConfigReadStage::DownloadPending == m_stage");
    unsigned char nResult = sub_000000014352CA50(pArg1->p10, pArg1->pC0, nullptr);
    pArg1->pC0 = nullptr;
    if (nResult != 0)
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\async_state\\async_config_read_state.cpp", 380, (char const*)"Failed to download missing config. Error(%u) : %s", nResult, tactResultString(nResult));
        return nResult;
    }
    Object_1435A9F60_2 tLocal2;
    sub_00000001434E4CA0(&tLocal2, sub_0000000143507050(&pArg1->nA0), (void*)(unsigned long long)(unsigned int)sub_0000000143537270(&pArg1->nA0));
    if (sub_00000001434DC690(&pArg1->n68, &tLocal2))
    {
        Object_1435A9F60_3 tLocal3;
        sub_000000014354D430(&tLocal3, &pArg1->n68);
        if (pArg1->nCC < 3)
        {
            if (0 != 1)
                LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\async_state\\async_config_read_state.cpp", 394, (char const*)"Data mismatch detected during download. Checksum failed for config: %s. Retrying.", &tLocal3);
            ++pArg1->nCC;
            Call_sub_0000000140ACD610(sub_000000014355F1B0(&pArg1->p10->n450), pArg1->nC8);
            pArg1->n40 = 2;
            return false;
        }
        else
        {
            if (0 != 1)
                LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\async_state\\async_config_read_state.cpp", 403, (char const*)"Exhausted retry attempts for downloading config: %s. ", &tLocal3);
            return true;
        }
    }
    if (!Call_sub_0000000140AC44C0(pArg1))
    {
        Object_1435A9F60_4 tLocal4;
        sub_000000014354D430(&tLocal4, &pArg1->n68);
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\async_state\\async_config_read_state.cpp", 412, (char const*)"Config with key %s was downloaded, but is invalid.", &tLocal4);
        sub_0000000143532BF0(&pArg1->p10->n2A8, (void*)"config_read.invalid_config.download", (void*)1, 1.0f);
        return true;
    }
    return false;
}

