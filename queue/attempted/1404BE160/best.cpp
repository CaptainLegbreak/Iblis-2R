// iblis: std:c++17
// Follows the player's place for the sounds of the surroundings: when the player has moved far enough, or the setting that
// decides how many are heard has changed, it goes over the emitters again.
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <tuple>
namespace entt { enum class entity : std::uint32_t; }

struct Unit_1404BE160;
struct Point2_1404BE160 { float x, y; };
struct Point3_1404BE160 { float x, y, z; };
struct Vector3_1404BE160
{
    float x, y, z;
    Vector3_1404BE160() {}
    operator const Point3_1404BE160&() const { return *(const Point3_1404BE160*)this; }
};
Point2_1404BE160 sub_00000001404DBDA0(Unit_1404BE160* pUnit);   // 0x00000001404DBDA0
struct Ground_1404BC7C0
{
    Vector3_1404BE160 sub_00000001404BC7C0(Point2_1404BE160 tPlace, Unit_1404BE160* pUnit, bool bFlag);   // 0x00000001404BC7C0
};
struct Context_1404D6780
{
    char aUnknown00[0x18];
    Ground_1404BC7C0* p18;                  // 0x18
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780

extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit_1404BE160* sub_000000014006B290(int nId);   // 0x000000014006B290
struct Box_1404BE160
{
    char aUnknown00[0x68];
    int n68;                                // 0x68
    int n6C;                                // 0x6C
};
struct Room_1404BE160
{
    char aUnknown00[0x18];
    Box_1404BE160* p18;                     // 0x18
};
Room_1404BE160* UNITS_GetRoom(Unit_1404BE160* pUnit);   // 0x0000000140237CA0

struct Instance_14152C930
{
    char aUnknown00[0x129090];
    unsigned char nMode;                    // 0x129090
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
extern bool g_0000000141D39C9A;   // 0x0000000141D39C9A

inline unsigned char GetLevel()
{
    switch (sub_00000001407EA880()->nMode)
    {
    case 1: return 0;
    case 2: return 1;
    case 3: return 2;
    case 4: return 3;
    }
    return 0;
}

struct First_1404C4410 { int a00[4]; };
struct Second_1404C4410 { int a00[5]; };
struct A_140175400 {};
struct B_14051F3D0 { int aData[24]; };
struct XA_1404C8310 { int nUnused; };
struct XB_1407C1D70 { int nUnused; };

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// What the visit is handed: the place, the radius, the registry and the level, each by reference.
struct Visit_1404BE160
{
    const __m128* pPlace;                   // 0x00
    const float* pRadius;                   // 0x08
    void* const* ppRegistry;                // 0x10
    const unsigned char* pLevel;            // 0x18
    void operator()(entt::entity nEntity, const B_14051F3D0& tB) const;
};

using View_1404C4410 = entt::basic_view<entt::entity, entt::exclude_t<>, First_1404C4410, Second_1404C4410>;
View_1404C4410::iterator sub_00000001404C5410();   // 0x00000001404C5410
template<> View_1404C4410::iterator View_1404C4410::begin() const;   // 0x00000001404C4410
// non-original: the library's own body, given again only to have it inlined and to name the default constructor
template<> __forceinline View_1404C4410::iterator View_1404C4410::end() const
{
    return *this ? iterator{view->begin(), view->end(), view->end(), unchecked(view), filter} : sub_00000001404C5410();
}

using View_1407CD890 = entt::basic_view<entt::entity, entt::exclude_t<XA_1404C8310, XB_1407C1D70, First_1404C4410>, A_140175400, B_14051F3D0, Second_1404C4410>;
template<> template<> void View_1407CD890::traverse<A_140175400, Visit_1404BE160>(Visit_1404BE160) const;   // 0x00000001407CD890
template<> template<> void View_1407CD890::traverse<B_14051F3D0, Visit_1404BE160>(Visit_1404BE160) const;   // 0x00000001407CDA50
template<> template<> void View_1407CD890::traverse<Second_1404C4410, Visit_1404BE160>(Visit_1404BE160) const;   // 0x00000001407CDC10

template <class T>
using Storage = typename entt::storage_traits<entt::entity, T>::storage_type;
struct Registry_1404CCB00
{
    Storage<First_1404C4410>& Assure();   // 0x00000001404CCB00
};
struct Registry_1404CCCF0
{
    Storage<Second_1404C4410>& Assure();   // 0x00000001404CCCF0
};
struct Registry_140175400
{
    Storage<A_140175400>& Assure();   // 0x0000000140175400
};
struct Registry_14051F3D0
{
    Storage<B_14051F3D0>& Assure();   // 0x000000014051F3D0
};
struct Registry_1404C8310
{
    Storage<XA_1404C8310>& Assure();   // 0x00000001404C8310
};
struct Registry_1407C1D70
{
    Storage<XB_1407C1D70>& Assure();   // 0x00000001407C1D70
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Owner_1404BE160
{
    char aUnknown000[0xF74];
    bool bAgain;                            // 0xF74
    float fStep;                            // 0xF78
    char aUnknownF7C[4];
    float aPlace[4];                        // 0xF80

    void sub_00000001404BA8A0(Point3_1404BE160* pPlace, Box_1404BE160* pBox, int nX, int nY);   // 0x00000001404BA8A0
    void sub_00000001404BE160();
};

// 0x00000001404BE160
void Owner_1404BE160::sub_00000001404BE160()
{
    void* pRegistry = sub_000000014066B4D0();
    Point3_1404BE160 tPlace;
    if (Unit_1404BE160* pUnit = sub_000000014006B290(g_PlayerIndex))
    {
        const Point2_1404BE160 tXY = sub_00000001404DBDA0(pUnit);
        tPlace = sub_00000001404D6780()->p18->sub_00000001404BC7C0(tXY, pUnit, false);
    }
    else
    {
        Unit_1404BE160* pOther = sub_000000014006B290(g_PlayerIndex);
        if (!pOther)
            return;
        Room_1404BE160* pRoom = UNITS_GetRoom(pOther);
        if (!pRoom)
            return;
        Box_1404BE160* pBox = pRoom->p18;
        sub_00000001404BA8A0(&tPlace, pBox, pBox->n68 / 2, pBox->n6C / 2);
    }
    const __m128 vPlace = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&tPlace.x)), _mm_load_ss(&tPlace.z));

    static unsigned char s_nLevel = GetLevel();   // 0x0000000141EA71E4
    const unsigned char nLevel = GetLevel();
    if (nLevel != s_nLevel)
    {
        bAgain = true;
        s_nLevel = nLevel;
    }
    else if (!bAgain)
    {
        const __m128 vMoved = _mm_sub_ps(_mm_loadu_ps(aPlace), vPlace);
        const __m128 vSquare = _mm_mul_ps(vMoved, vMoved);
        __m128 vSum = _mm_shuffle_ps(vSquare, vSquare, _MM_SHUFFLE(2, 1, 2, 1));
        __m128 vDot = _mm_add_ss(vSquare, vSum);
        vSum = _mm_shuffle_ps(vSum, vSum, _MM_SHUFFLE(1, 1, 1, 1));
        vDot = _mm_add_ss(vDot, vSum);
        if (!g_0000000141D39C9A && fStep * fStep > _mm_cvtss_f32(vDot))
            return;
    }
    _mm_storeu_ps(aPlace, vPlace);

    {
        View_1404C4410 tView{ ((Registry_1404CCB00*)pRegistry)->Assure(), ((Registry_1404CCCF0*)pRegistry)->Assure() };
        if (tView.begin() == tView.end())
            bAgain = false;
    }

    const float fRadius = 22500.0f;
    const __m128 vCenter = vPlace;
    void* const pWorld = pRegistry;
    const unsigned char nHeard = GetLevel();
    View_1407CD890 tView{ ((Registry_140175400*)pWorld)->Assure(), ((Registry_14051F3D0*)pWorld)->Assure(), ((Registry_1404CCCF0*)pWorld)->Assure(),
                          ((Registry_1404C8310*)pWorld)->Assure(), ((Registry_1407C1D70*)pWorld)->Assure(), ((Registry_1404CCB00*)pWorld)->Assure() };
    tView.each(Visit_1404BE160{ &vCenter, &fRadius, &pWorld, &nHeard });
}
