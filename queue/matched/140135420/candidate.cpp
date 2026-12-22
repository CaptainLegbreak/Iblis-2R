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
struct D2DynamicPathStrc
{
    unsigned short wOffsetX; // 0x00
    unsigned short wPosX;    // 0x02
    unsigned short wOffsetY; // 0x04
    unsigned short wPosY;    // 0x06
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nXPos; // 0x10
    int nYPos; // 0x14
};

struct D2UnitStrc
{
    int dwUnitType; // 0x00
    char pad0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath; // 0x38
        D2StaticPathStrc* pStaticPath;   // 0x38
    };
};

enum D2C_UnitTypes
{
    UNIT_PLAYER,
    UNIT_MONSTER,
    UNIT_OBJECT,
    UNIT_MISSILE,
    UNIT_ITEM,
    UNIT_TILE
};

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nXPos;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->nYPos;
    default:
        if (pUnit->pDynamicPath)
            return Get_L(pUnit->pDynamicPath->wPosY);
        return 0;
    }
}

// Whether two units stand on the same tile.
// 0x0000000140135420
int sub_0000000140135420(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2)
{
    int nX1 = UNITS_GetXPosition(pUnit1);
    int nY1 = UNITS_GetYPosition(pUnit1);
    int nX2 = UNITS_GetXPosition(pUnit2);
    int nY2 = UNITS_GetYPosition(pUnit2);
    if (nX1 == nX2 && nY1 == nY2)
        return 1;
    return 0;
}
