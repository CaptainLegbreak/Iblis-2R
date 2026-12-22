#include <xmmintrin.h>
#include <intrin.h>
// non-original: a store or load written as an intrinsic, which the compiler moves less freely than a plain one
template<unsigned long long N> struct Raw_L;
template<> struct Raw_L<1> { typedef char T; static __forceinline void Put(volatile void* p, char v) { __iso_volatile_store8((volatile char*)p, v); } static __forceinline char Get(const volatile void* p) { return __iso_volatile_load8((const volatile char*)p); } };
template<> struct Raw_L<2> { typedef short T; static __forceinline void Put(volatile void* p, short v) { __iso_volatile_store16((volatile short*)p, v); } static __forceinline short Get(const volatile void* p) { return __iso_volatile_load16((const volatile short*)p); } };
template<> struct Raw_L<4> { typedef int T; static __forceinline void Put(volatile void* p, int v) { __iso_volatile_store32((volatile int*)p, v); } static __forceinline int Get(const volatile void* p) { return __iso_volatile_load32((const volatile int*)p); } };
template<> struct Raw_L<8> { typedef __int64 T; static __forceinline void Put(volatile void* p, __int64 v) { __iso_volatile_store64((volatile __int64*)p, v); } static __forceinline __int64 Get(const volatile void* p) { return __iso_volatile_load64((const volatile __int64*)p); } };
template<class D, class V> __forceinline void Put_L(D& d, V v) { D t = (D)v; Raw_L<sizeof(D)>::Put(&d, *(typename Raw_L<sizeof(D)>::T*)&t); }
template<class V> __forceinline void Put_L(float& d, V v) { _mm_store_ss(&d, _mm_set_ss((float)v)); }
template<class D> __forceinline D Get_L(const D& d) { typename Raw_L<sizeof(D)>::T t = Raw_L<sizeof(D)>::Get(&d); return *(D*)&t; }
__forceinline float Get_L(const float& d) { return _mm_cvtss_f32(_mm_load_ss(&d)); }
// Full Unknown004F1430.cpp381, validated ClientDo3.
struct Unit
{
    int type;
    char gap4[0x120];
    unsigned flags;
};
struct Unit_140076480;
struct Room_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480*); // 0x140076480
struct Level
{
    char gap[0x1F8];
    int id;
};
struct DrlgRoom
{
    char gap[0x90];
    Level* level;
};
struct Room
{
    char gap[0x18];
    DrlgRoom* data;
};
Room* UNITS_GetRoom(Unit*); // 0x14027EBF0
// iblis: differs same actual Unit/Room prefix identities.
int sub_0000000140076D10(Unit*, Unit*, int); // 0x140076D10
// Complete primary CUNIT_IsHostileTo ordinary role; actual modern third=-1 retained, API opaque.
// Full Dungeon.cpp1142 -> DrlgRoom level accessor -> town classifier layers.
inline int LevelId(DrlgRoom* r)
{
    return Get_L(r->level->id);
}
inline int IsTownLevel(int id)
{
    switch (id)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    }
    return 0;
}
inline int Town(Room* r)
{
    if (!r)
        return 0;
    return IsTownLevel(LevelId(r->data));
}
// 0x140200BA0
int sub_0000000140200BA0(Unit* u, int unusedId, int unusedLevel)
{
    int ok = 0;
    auto target = reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));
    if (target && !Town(UNITS_GetRoom(u)) && !Town(UNITS_GetRoom(target)))
    {
        switch (target->type)
        {
        case 0:
        case 1:
            ok = sub_0000000140076D10(u, target, -1);
            break;
        }
    }
    if (!ok)
        return 0;
    if (u)
        u->flags |= 0x40;
    return 1;
}
