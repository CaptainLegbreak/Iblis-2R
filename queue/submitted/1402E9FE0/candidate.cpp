// The Debug build's source for this function (Iblis-2R-Debug 0x140C833A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14057B090 {
static __forceinline int sub_000000014057B090(unsigned short* pArg1, int nArg2)
{
    *pArg1 = (unsigned short)(*pArg1 & 0xFFFFE0FF | nArg2 << 8);
    return *pArg1;
}

}
namespace dbg_140BE1320 {
static __forceinline int sub_0000000140BE1320(unsigned short nArg1)
{
    return (nArg1 & 0x1F00) >> 8;
}

}
#define D2_ASSERT_TEXT(expr, text) ((void)0)
#define D2_ASSERT(...) ((void)0)
enum class Byte : unsigned char {};
struct Object_140C833A0;
struct Object_140C833A0
{
    char _unk0x00[0xE];
    unsigned short n0E;                     // 0x0E
    char _unk0x10[0x6A0];
    unsigned char n6B0;                     // 0x6B0
};

static __forceinline int sub_000000014057B090(unsigned short* a0, int a1) { return dbg_14057B090::sub_000000014057B090((unsigned short*)a0, a1); }
static __forceinline int sub_0000000140BE1320(unsigned short a0) { return dbg_140BE1320::sub_0000000140BE1320((unsigned short)a0); }

// 0x00000001402E9FE0
void sub_00000001402E9FE0(Object_140C833A0* pArg1, int nArg2, int nArg3)
{
    int nLocal1 = pArg1->n0E & 0xFFFFE0FF;
    int nLocal2;
    if (Byte(pArg1->n6B0) != Byte(1))
        nLocal2 = 5;
    else
        nLocal2 = 4;
    int nLocal3 = nArg2 + nArg3 * nLocal2;
    if (nLocal3 < sub_0000000140BE1320(pArg1->n0E))
        return;
    sub_000000014057B090(&pArg1->n0E, nArg2 + nArg3 * nLocal2);
    D2_ASSERT_TEXT(nLocal1 == (pArg1->n0E & 0xFFFFE0FF), "dwPlayerFlags == (DWORD)(((SCLIENT*)hClient)->wPlayerFlags & (~SAVE_MASK_LEVEL))");
}
