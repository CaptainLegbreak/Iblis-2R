#include <emmintrin.h>

struct Settings_140FC6570
{
    int nKind;                              // 0x00
};
struct Float4_140FC6570
{
    float x, y, z, w;
};
struct Query_140FC6570
{
    const Settings_140FC6570* pSettings;    // 0x00
    char a08[0x18];
    void* p20;                              // 0x20
    Float4_140FC6570 tLimits;               // 0x28

    void sub_0000000140FC6570(void* p2, void* p3);   // 0x0000000140FC6570
};
void sub_0000000141022E30(Query_140FC6570* pQuery, void* p2, void* p3);   // 0x0000000141022E30
void sub_0000000141023770(Query_140FC6570* pQuery, void* p2, void* p3);   // 0x0000000141023770
void sub_0000000141025930(Query_140FC6570* pQuery, void* p2, void* p3);   // 0x0000000141025930
void sub_00000001410284B0(Query_140FC6570* pQuery, void* p2, void* p3);   // 0x00000001410284B0
void sub_000000014102B4F0(Query_140FC6570* pQuery, void* p2, void* p3);   // 0x000000014102B4F0
void sub_000000014102C070(Query_140FC6570* pQuery, void* p2, void* p3);   // 0x000000014102C070

inline int Bits(float f) { return _mm_cvtsi128_si32(_mm_castps_si128(_mm_set_ss(f))); }
inline bool IsInfinite(float f) { return Bits(f) == 0x7F800000 || Bits(f) == 0xFF800000; }
inline bool IsNan(float f) { return (unsigned int)(Bits(f) & 0x7FFFFFFF) > 0x7F800000; }
inline int FiniteMask(float f) { return IsInfinite(f) || IsNan(f) ? 0 : -1; }
struct Mask2_140FC6570
{
    int a[2];

    Mask2_140FC6570() {}
    Mask2_140FC6570(int x, int y) { a[0] = x; a[1] = y; }
};
struct Mask4_140FC6570
{
    int a[4];

    Mask4_140FC6570() {}
    Mask4_140FC6570(int x, int y, int z, int w) { a[0] = x; a[1] = y; a[2] = z; a[3] = w; }
};
inline Mask4_140FC6570 IsFinite(const Float4_140FC6570& t) { Mask4_140FC6570 r; r.a[0] = FiniteMask(t.x); r.a[1] = FiniteMask(t.y); r.a[2] = FiniteMask(t.z); r.a[3] = FiniteMask(t.w); return r; }
inline bool Any(const Mask2_140FC6570& t)
{
    for (unsigned int i = 0; i < 2; ++i)
    {
        if (t.a[i])
            return true;
    }
    return false;
}
inline bool Any(const Mask4_140FC6570& t)
{
    return Any(Mask2_140FC6570(t.a[0] | t.a[2], t.a[1] | t.a[3]));
}

// Runs the query in the version for its kind of settings, with the limits when any of them is finite.
// 0x0000000140FC6570
void Query_140FC6570::sub_0000000140FC6570(void* p2, void* p3)
{
    const int nKind = pSettings->nKind;
    const bool bLimited = Any(IsFinite(tLimits));
    if (nKind == 2 && p20)
    {
        if (bLimited)
            sub_0000000141023770(this, p2, p3);
        else
            sub_0000000141022E30(this, p2, p3);
    }
    else if (nKind != 0)
    {
        if (bLimited)
            sub_00000001410284B0(this, p2, p3);
        else
            sub_0000000141025930(this, p2, p3);
    }
    else
    {
        if (bLimited)
            sub_000000014102C070(this, p2, p3);
        else
            sub_000000014102B4F0(this, p2, p3);
    }
}
