#include <xmmintrin.h>

struct Store_140F46D30
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680
extern __m128 g_00000001425321C0;   // 0x00000001425321C0
// iblis: differs four floats on a 16-byte boundary: the original reads it with one aligned load
extern __m128 g_00000001425321D0;   // 0x00000001425321D0
// iblis: differs four floats on a 16-byte boundary: the original reads it with one aligned load
extern __m128 g_00000001425321B0;   // 0x00000001425321B0
// iblis: differs four floats on a 16-byte boundary: the original reads it with one aligned load
extern __m128 g_0000000142531EA0;   // 0x0000000142531EA0
// iblis: differs four floats on a 16-byte boundary: the original reads it with one aligned load
struct Owner_140F46D30
{
    unsigned char aUnknown00[0x20];
    Store_140F46D30* pStore;                // 0x20
};
struct alignas(16) Row_140F484C0
{
    __m128 v;

    Row_140F484C0();   // 0x00000001402DCFB0
};
struct Matrix_140F484C0
{
    Row_140F484C0 r[4];                     // 0x00
};
bool sub_0000000140F47CF0(Owner_140F46D30* pOwner, const Matrix_140F484C0* pMatrix, void* pFirst, void* pSecond, int nKind, int nThird, unsigned int nFlags, void* pTarget);   // 0x0000000140F47CF0
void sub_0000000140F47E90(Owner_140F46D30* pOwner, const Matrix_140F484C0* pMatrix, void* pFirst, void* pSecond, unsigned int nFlags, bool bMove, bool bTurn);   // 0x0000000140F47E90

// Samples a shape in its place: takes the place's position, its axes or neither, as the two switches say.
// 0x0000000140F484C0
void sub_0000000140F484C0(Owner_140F46D30* pOwner, void* pFirst, void* pSecond, int nKind, int nThird, unsigned int nFlags, void* pTarget, bool bMove, bool bTurn)
{
    Matrix_140F484C0 t;
    const bool bPosition = bMove && (nKind == 0 || nKind == 5);
    if (bPosition | bTurn)
    {
        const Store_140F46D30* const pStore = pOwner->pStore ? pOwner->pStore : &g_0000000141FA2680;
        const __m128* const p = reinterpret_cast<const __m128*>(pStore);
        __m128 r0 = _mm_loadu_ps((const float*)&p[0]);
        __m128 r1 = _mm_loadu_ps((const float*)&p[1]);
        __m128 r2 = _mm_loadu_ps((const float*)&p[2]);
        __m128 r3 = _mm_loadu_ps((const float*)&p[3]);
        if (!bTurn)
        {
            r0 = g_00000001425321C0;
            r1 = g_00000001425321D0;
            r2 = g_00000001425321B0;
        }
        if (!bPosition)
            r3 = g_0000000142531EA0;
        t.r[0].v = r0;
        t.r[1].v = r1;
        t.r[2].v = r2;
        t.r[3].v = r3;
    }
    else
    {
        const __m128 f = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
        t.r[0].v = f;
        t.r[1].v = _mm_shuffle_ps(f, f, 0x93);
        t.r[2].v = _mm_shuffle_ps(f, f, 0x4e);
        t.r[3].v = _mm_shuffle_ps(f, f, 0x39);
    }
    if (sub_0000000140F47CF0(pOwner, &t, pFirst, pSecond, nKind, nThird, nFlags, pTarget) && nKind == 5)
        sub_0000000140F47E90(pOwner, &t, pFirst, pSecond, nFlags, bMove, bTurn);
}
