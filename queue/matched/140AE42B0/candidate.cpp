// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_140AEC610
{

struct SRWLOCK_140AEC610 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_140AEC610* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_140AEC610* pLock);

// A nine-byte key.
struct Key_140AEC610
{
    unsigned char aBytes[9];
};

struct Table_140AEC610
{
    char pad000[0x948];
    SRWLOCK_140AEC610 aLocks[16];       // 0x948
};

struct Owner_140AEC530;
int sub_0000000140AEC530(Owner_140AEC530* pTable, unsigned const char* pKey, unsigned char nKind, void* pArg);   // 0x0000000140AEC530

// Runs 0x140AEC530 under the lock of the key's stripe: the key's bytes folded to four bits, offset by the kind.
// 0x0000000140AEC610
static __declspec(noinline) int sub_0000000140AEC610(Table_140AEC610* pThis, const Key_140AEC610* pKey, unsigned char nKind, void* pArg)
{
    Key_140AEC610 tKey = *pKey;
    unsigned int nHash_ = 0; unsigned int& nHash = nHash_;
    for (int i = 8; i >= 0; --i)
        nHash = tKey.aBytes[i] ^ nHash;
    SRWLOCK_140AEC610* pLock = &pThis->aLocks[((nHash >> 4) ^ nHash) + nKind & 0xF];
    struct G { SRWLOCK_140AEC610* p; G(SRWLOCK_140AEC610* q) : p(q) { AcquireSRWLockExclusive(p); } ~G() { ReleaseSRWLockExclusive(p); } } g(pLock);
    return sub_0000000140AEC530((Owner_140AEC530*)pThis, (unsigned const char*)&tKey, nKind, pArg);
}

template<class A0, class A1, class A2, class A3> __forceinline int Call(A0&& a0, A1&& a1, A2&& a2, A3&& a3)
{
    return sub_0000000140AEC610((Table_140AEC610*)a0, (const Key_140AEC610*)a1, (unsigned char)a2, (void*)a3);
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
// The Debug build's source for this function (Iblis-2R-Debug 0x1435F1FD0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1435FCCC0 {
struct D2Record14135F000Strc
{
    unsigned char pad0x00[0x10];        // 0x00
    unsigned char nField;               // 0x10
};

static __forceinline int sub_00000001435FCCC0(D2Record14135F000Strc* pRecord)
{
    return pRecord->nField;
}

}
namespace dbg_1435F1E80 {
struct Object_1435F1E80;
struct Object_1435F1E80
{
    char _unk0x00[0x58];
    unsigned char n58;                      // 0x58
};

static __forceinline unsigned char sub_00000001435FCCC0(void* a0) { return (unsigned char)dbg_1435FCCC0::sub_00000001435FCCC0((dbg_1435FCCC0::D2Record14135F000Strc*)a0); }

static __forceinline bool sub_00000001435F1E80(Object_1435F1E80* pArg1)
{
    return pArg1 && sub_00000001435FCCC0(&pArg1->n58);
}

}
namespace dbg_140FAF2F0 {
static __forceinline int sub_0000000140FAF2F0(void* pArg1)
{
    return 16;
}

}
namespace dbg_1435F0A00 {
struct Object_1435F0A00;
struct Object_1435F0A00
{
    unsigned char n00;                  // 0x00
};

static __forceinline int sub_0000000140FAF2F0(void* a0) { return dbg_140FAF2F0::sub_0000000140FAF2F0((void*)a0); }
namespace cas {
static __forceinline long long Ask_sub_0000000140B4BD10(char* a0, unsigned long long a1, unsigned char const* a2, unsigned long long a3) { return (long long)::Known_140B4BD10::Call(a0, a1, a2, a3); }
}

static __forceinline long long sub_00000001435F0A00(void* dst, unsigned long long dstLen, Object_1435F0A00* key)
{
    return cas::Ask_sub_0000000140B4BD10((char*)dst, dstLen, (unsigned char const*)(&key->n00), (unsigned long long)(unsigned int)sub_0000000140FAF2F0(&key->n00));
}

}
namespace dbg_1435FAEE0 {
static __forceinline void* sub_00000001435F0A00(void* a0, void* a1, void* a2) { return (void*)(unsigned long long)dbg_1435F0A00::sub_00000001435F0A00((void*)a0, (unsigned long long)(unsigned long long)a1, (dbg_1435F0A00::Object_1435F0A00*)a2); }

static __forceinline void* sub_00000001435FAEE0(void* pArg1, void* pArg2)
{
    return sub_00000001435F0A00(pArg1, (void*)33, pArg2);
}

}
struct Object_1435F1FD0;
struct Object_1435F1FD0_1;
struct Object_1435F1FD0_2;
struct Object_1435F1FD0_2
{
    char _unk0x00[0x28];
};
struct Object_1435F1FD0_1
{
    char _unk0x00[0x8];
    unsigned int n08;                       // 0x08
    char _unk0x0C[0x4];
};
struct Object_1435F1FD0
{
    char _unk0x00[0x58];
    unsigned char n58;                      // 0x58
};

static __forceinline bool casDynamicIsOpen(void* a0) { return dbg_1435F1E80::sub_00000001435F1E80((dbg_1435F1E80::Object_1435F1E80*)a0); }
static __forceinline void* sub_00000001435FAEE0(void* a0, void* a1) { return (void*)dbg_1435FAEE0::sub_00000001435FAEE0((void*)a0, (void*)a1); }
struct Table_140AEC610;
struct Key_140AEC610;
static __forceinline int Ask_sub_0000000140AEC610(Table_140AEC610* a0, Key_140AEC610 const* a1, unsigned char a2, void* a3) { return (int)::Known_140AEC610::Call(a0, a1, a2, a3); }
static __forceinline int Call_sub_0000000140AEC610(void* a0, void* a1, unsigned char a2, void* a3) { return (int)Ask_sub_0000000140AEC610((Table_140AEC610*)a0, (Key_140AEC610 const*)a1, (unsigned char)a2, (void*)a3); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AE42B0
int sub_0000000140AE42B0(Object_1435F1FD0* pArg1, void* pArg2, int* pArg3)
{
    if (!casDynamicIsOpen(pArg1))
        return 6;
    void* pLocal1 = &pArg1->n58;
    Object_1435F1FD0_1 tLocal2;
    int nLocal3 = Call_sub_0000000140AEC610(pLocal1, pArg2, 0, &tLocal2);
    if (nLocal3 != 0)
        return nLocal3;
    if (tLocal2.n08 < 30)
    {
        Object_1435F1FD0_2 tLocal4;
        sub_00000001435FAEE0(&tLocal4, pArg2);
        LogRelease((char const*)"casc", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\casc\\1.4.28\\src\\dynamic.cpp", 942, (char const*)"invalid file size detected for key '%s'", &tLocal4);
        *pArg3 = 0;
        return 9;
    }
    *pArg3 = tLocal2.n08 - 30;
    return 0;
}
