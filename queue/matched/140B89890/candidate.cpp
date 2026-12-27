// The Debug build's source for this function (Iblis-2R-Debug 0x143C63400) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
namespace dbg_1403625C0 {
static __forceinline int sub_00000001403625C0(void* pArg1, void* pArg2, void* pArg3)
{
    return pArg3 ? memcmp(pArg1, pArg2, (unsigned long long)pArg3) : 0;
}

}
namespace dbg_140353380 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_00000001403625C0(void* a0, void* a1, void* a2) { return dbg_1403625C0::sub_00000001403625C0((void*)a0, (void*)a1, (void*)a2); }

static __forceinline int sub_0000000140353380(long long nArg1, long long nArg2, long long nArg3, unsigned long long nArg4, void* pArg5, unsigned long long nArg6)
{
    BC_ASSERT_ARGS((unsigned long long)nArg3 <= nArg2, "pos1 <= s1_size", "pos1", sub_0000000140334FE0, nArg3, nArg2);
    long long nLocal1 = nArg2 - nArg3;
    if (nArg4 < nLocal1)
        nLocal1 = nArg4;
    long long nLocal2 = nLocal1;
    if (nArg6 < nLocal2)
        nLocal2 = nArg6;
    int nLocal3 = sub_00000001403625C0((void*)(nArg1 + nArg3), pArg5, (void*)nLocal2);
    if (nLocal3 != 0)
        return nLocal3;
    return (int)nLocal1 - *(int*)&nArg6;
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140362550 {
struct sub_0000000140362550_Pair
{
    void* pFirst;                                    // +0x00
    void* pSecond;                                   // +0x08
};

static __forceinline int sub_0000000140353380(void* a0, void* a1, int a2, void* a3, void* a4, void* a5) { return (int)dbg_140353380::sub_0000000140353380((long long)(unsigned long long)a0, (long long)(unsigned long long)a1, (long long)a2, (unsigned long long)(unsigned long long)a3, (void*)a4, (unsigned long long)(unsigned long long)a5); }

static __forceinline int sub_0000000140362550(const sub_0000000140362550_Pair* pTarget, const sub_0000000140362550_Pair* pSource)
{
    return (int)sub_0000000140353380(pTarget->pFirst, pTarget->pSecond, 0, pTarget->pSecond, pSource->pFirst, pSource->pSecond);
}

}
namespace dbg_14034CF20 {
struct sub_0000000140362550_Pair;

static __forceinline int sub_0000000140362550(sub_0000000140362550_Pair const* a0, sub_0000000140362550_Pair const* a1) { return (int)dbg_140362550::sub_0000000140362550((const dbg_140362550::sub_0000000140362550_Pair*)a0, (const dbg_140362550::sub_0000000140362550_Pair*)a1); }

static __forceinline bool sub_000000014034CF20(void* pArg1, void* pArg2)
{
    return !sub_0000000140362550((sub_0000000140362550_Pair const*)pArg1, (sub_0000000140362550_Pair const*)pArg2);
}

}
struct Object_143C63400;
struct Object_143C63400_1;
struct Object_143C63400_1
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    unsigned char n08;                      // 0x08
};
struct Object_143C63400
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    unsigned char n08;                      // 0x08
};

static __forceinline bool sub_000000014034CF20(void* a0, void* a1) { return dbg_14034CF20::sub_000000014034CF20((void*)a0, (void*)a1); }

// 0x0000000140B89890
bool sub_0000000140B89890(void* pArg1, void* pArg2)
{
    bool bLocal1 = false;
    if (((Object_143C63400*)pArg1)->n00 == 3 || ((Object_143C63400*)pArg1)->n00 == 4 || ((Object_143C63400*)pArg1)->n00 == 5)
        bLocal1 = ((Object_143C63400*)pArg1)->n00 == ((Object_143C63400_1*)pArg2)->n00;
    else
        bLocal1 = ((Object_143C63400*)pArg1)->n00 == ((Object_143C63400_1*)pArg2)->n00 && sub_000000014034CF20(&((Object_143C63400*)pArg1)->n08, &((Object_143C63400_1*)pArg2)->n08);
    return bLocal1;
}
