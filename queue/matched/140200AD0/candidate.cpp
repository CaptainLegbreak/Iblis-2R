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
// 0x0000000140200AD0  both units outside town and the pair passes 0x140076D10

struct D2DrlgLevelStrc
{
    unsigned char _unk00[0x1F8];
    int nLevelId;
};

struct D2DrlgRoomStrc
{
    unsigned char _unk00[0x90];
    D2DrlgLevelStrc* pLevel;
};

struct D2ActiveRoomStrc
{
    unsigned char _unk00[0x18];
    D2DrlgRoomStrc* data;
};

struct D2UnitStrc
{
    int dwUnitType;
};

struct Room_140076480;
struct Unit_140076480;
Room_140076480* sub_0000000140076480(Unit_140076480* p0);   // 0x0000000140076480
int sub_0000000140076D10(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue); // 0x0000000140076D10
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);                           // 0x000000014027EBF0

// Inlined from DrlgDrlg.cpp by LTCG.
inline int DRLG_GetLevelId(D2DrlgLevelStrc* pLevel)
{
    return Get_L(pLevel->nLevelId);
}

// Inlined from DrlgRoom.cpp by LTCG.
inline int DRLGROOM_GetLevelId(D2DrlgRoomStrc* data)
{
    return DRLG_GetLevelId(data->pLevel);
}

// Inlined from Dungeon.cpp by LTCG.
inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
    {
        switch (DRLGROOM_GetLevelId(pRoom->data))
        {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return 1;
        }
    }
    return 0;
}

static __forceinline int UNITS_IsInTown(D2UnitStrc* const& pUnit)
{
    return DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit));
}

// 0x0000000140200AD0
int sub_0000000140200AD0(D2UnitStrc* pUnit)
{
    D2UnitStrc* pTarget = ((D2UnitStrc*)sub_0000000140076480((Unit_140076480*)pUnit));
    if (pTarget && !UNITS_IsInTown(pUnit) && !UNITS_IsInTown(pTarget))
    {
        switch (pTarget->dwUnitType)
        {
        case 0:
        case 1:
            if (sub_0000000140076D10(pUnit, pTarget, -1))
                return 1;
        }
    }
    return 0;
}
