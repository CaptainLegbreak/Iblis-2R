// iblis: std:c++17
#include <intrin.h>
#include <cstdint>
#include <tuple>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Matrix_1405AD0F0
{
    __m128 r0;                                 // 0x00
    __m128 r1;                                 // 0x10
    __m128 r2;                                 // 0x20
    __m128 r3;                                 // 0x30

    
};
// The matrix of a position, a rotation and a scale.
Matrix_1405AD0F0 sub_0000000140B51B50(const __m128& vPosition, const __m128& qRotation, const __m128& vScale);   // 0x0000000140B51B50
inline Matrix_1405AD0F0 Compose(__m128 vPosition, __m128 qRotation, __m128 vScale) { return sub_0000000140B51B50(vPosition, qRotation, vScale); }
__m128 sub_00000001406F22C0(unsigned long long nHandle);   // 0x00000001406F22C0
__m128 sub_00000001406F2330(unsigned long long nHandle);   // 0x00000001406F2330

static const __m128 kOne = { 1.0f, 1.0f, 1.0f, 1.0f };
struct Vec4 { __m128 v; Vec4(__m128 a) : v(a) {} };
struct Trs { __m128 p, q, s; };
inline Matrix_1405AD0F0 Compose2(const Vec4& p, const Vec4& q, const Vec4& s) { return sub_0000000140B51B50(p.v, q.v, s.v); }
inline Matrix_1405AD0F0 Compose3(__m128 p, __m128 q, __m128 s = kOne) { return sub_0000000140B51B50(p, q, s); }
struct Attachment_14069B910
{
    Matrix_1405AD0F0 tLocal;                   // 0x00
    Matrix_1405AD0F0 tWorld;                   // 0x40
    Matrix_1405AD0F0 tPrevious;                // 0x80
    entt::entity nParent;                      // 0xC0

    void SetParent(entt::registry& tRegistry, entt::entity nChild, entt::entity nNew);   // 0x000000014069B910

    void SetLocal(const Matrix_1405AD0F0 t)
    {
        tLocal = t;
        if (nParent == entt::null)
        {
            tPrevious = tWorld;
            tWorld = t;
        }
    }
};
struct Body_1405AD0F0
{
    unsigned long long nHandle;                // 0x00
    char a08[0x28];
};
struct Tag_1405AD0F0 {};

// Takes each one off its parent and puts it where its body is.
struct Visit_1405AD0F0
{
    entt::registry* pRegistry;                 // 0x00

    void operator()(const entt::entity nEntity, Attachment_14069B910& tAttachment, Body_1405AD0F0& tBody) const
    {
        tAttachment.SetParent(*pRegistry, nEntity, entt::null);
        tAttachment.SetLocal(Compose(sub_00000001406F2330(tBody.nHandle), sub_00000001406F22C0(tBody.nHandle), kOne));
    }
};

// The walks over the first two pools: basic_view::traverse, two instances that the original keeps out of line.
void sub_00000001405AEC10(const void* pView, Visit_1405AD0F0 tVisit);   // 0x00000001405AEC10
void sub_00000001405AEE40(const void* pView, Visit_1405AD0F0 tVisit);   // 0x00000001405AEE40
template<> template<> inline void entt::basic_view<entt::entity, entt::exclude_t<>, Attachment_14069B910, Body_1405AD0F0, Tag_1405AD0F0>::traverse<Attachment_14069B910, Visit_1405AD0F0>(Visit_1405AD0F0 tVisit) const { sub_00000001405AEC10(this, tVisit); }
template<> template<> inline void entt::basic_view<entt::entity, entt::exclude_t<>, Attachment_14069B910, Body_1405AD0F0, Tag_1405AD0F0>::traverse<Body_1405AD0F0, Visit_1405AD0F0>(Visit_1405AD0F0 tVisit) const { sub_00000001405AEE40(this, tVisit); }

// 0x00000001405AD0F0
template void entt::basic_view<entt::entity, entt::exclude_t<>, Attachment_14069B910, Body_1405AD0F0, Tag_1405AD0F0>::each(Visit_1405AD0F0) const;
