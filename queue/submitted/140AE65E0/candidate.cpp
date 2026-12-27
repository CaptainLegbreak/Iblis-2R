// The Debug build's source for this function (Iblis-2R-Debug 0x14360E6C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1403361E0 {
void* memset(void*, int, unsigned long long);   // 0x00000001414E2C00
static __forceinline void Call_memset(void* a0, void* a1, void* a2) { memset((void*)a0, (int)(unsigned long long)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline void sub_00000001403361E0(void* dst, void* count)
{
    Call_memset(dst, nullptr, count);
}

}
namespace dbg_140344000 {
static __forceinline void* sub_0000000140344000(unsigned int* pArg1, unsigned int* pArg2)
{
    unsigned int* pLocal1 = *pArg1 < *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14360E6C0;
struct Object_14360E6C0_1;
struct Object_14360E6C0_2;
struct Object_14360E6C0_3;
struct Object_14360E6C0
{
    void* p00;                          // 0x00
    char _unk0x08[0x8];
    unsigned int n10;                   // 0x10
    unsigned int n14;                   // 0x14
    unsigned int n18;                   // 0x18
    unsigned char n1C;                  // 0x1C
    char _unk0x1D[0x3];
    Object_14360E6C0_2* p20;            // 0x20
};
struct Object_14360E6C0_1
{
    char _unk0x00[0xC];
    unsigned int n0C;                   // 0x0C
};
struct Object_14360E6C0_2
{
    char _unk0x00[0x18];
    void* p18;                          // 0x18
};
struct Object_14360E6C0_3
{
    unsigned int n00;                   // 0x00
};

static __forceinline void* sub_00000001403361E0(void* a0, void* a1) { dbg_1403361E0::sub_00000001403361E0((void*)a0, (void*)a1); return (void*)0; }
static __forceinline void* sub_0000000140344000(void* a0, void* a1) { return (void*)dbg_140344000::sub_0000000140344000((unsigned int*)a0, (unsigned int*)a1); }
extern "C" void* memcpy(void*, const void*, unsigned long long);

// 0x0000000140AE65E0
void sub_0000000140AE65E0(Object_14360E6C0_1* pArg1, Object_14360E6C0* pArg2, int nArg3, unsigned char nArg4)
{
    BC_ASSERT_TEXT(pArg2->n18 < pArg1->n0C, "pendingChunk.offsetInCachedPage < cachePageSize");
    BC_ASSERT_TEXT(pArg2->n18 + pArg2->n10 <= pArg1->n0C, "pendingChunk.offsetInCachedPage + pendingChunk.chunkSize <= cachePageSize");
    memcpy(pArg2->p00, (char*)pArg2->p20->p18 + pArg2->n18, (unsigned long long)pArg2->n10);
    pArg2->p20 = 0;
    int nLocal1 = nArg3 - pArg2->n18;
    pArg2->n14 = ((Object_14360E6C0_3*)sub_0000000140344000(&pArg2->n10, &nLocal1))->n00;
    if (pArg2->n14 < pArg2->n10)
    {
        sub_00000001403361E0((char*)pArg2->p00 + pArg2->n14, (void*)(unsigned long long)(pArg2->n10 - pArg2->n14));
    }
    pArg2->n1C = nArg4;
}
