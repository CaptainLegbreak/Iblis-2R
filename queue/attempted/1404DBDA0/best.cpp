#include <emmintrin.h>
// Non-original observed path/offset/unit prefixes and explicit fixed16 vector-value view.
struct Path_54A600{int x,y;char pad8[8];unsigned int staticX,staticY;};
struct Offset_54A600{int unused,x,y;};
struct Graphics_54A600{char pad[0x448];Offset_54A600* offset;};
struct Unit_54A600{int kind;char pad4[0x34];Path_54A600* path;char pad40[0x38];Graphics_54A600* graphics;};
struct Point_54A600{float x,y;};
inline __m128 Fixed_54A600(int value,__m128 scale){return _mm_mul_ss(_mm_cvtepi32_ps(_mm_cvtsi32_si128(value)),scale);}
inline __m128 OffsetX_54A600(Graphics_54A600* graphics,__m128 scale){if(graphics&&graphics->offset)return Fixed_54A600(graphics->offset->x,scale);return _mm_setzero_ps();}
inline int OffsetY_54A600(Graphics_54A600* graphics){if(graphics&&graphics->offset)return graphics->offset->y;return 0;}
// Returns path coordinates plus optional fixed16 graphic offsets.
// 0x00000001404DBDA0
Point_54A600 sub_00000001404DBDA0(Unit_54A600* unit){__m128 scale=_mm_set_ss(1.0f/65536.0f);__m128 x=_mm_setzero_ps(),y=_mm_setzero_ps();switch(unit->kind){case 2:case 4:case 5:x=_mm_set_ss((float)unit->path->staticX);y=_mm_set_ss((float)unit->path->staticY);break;default:if(unit->path){x=_mm_castsi128_ps(_mm_cvtsi32_si128(unit->path->x));y=_mm_castsi128_ps(_mm_cvtsi32_si128(unit->path->y));x=_mm_cvtepi32_ps(_mm_castps_si128(x));y=_mm_cvtepi32_ps(_mm_castps_si128(y));x=_mm_mul_ss(x,scale);y=_mm_mul_ss(y,scale);}break;}Graphics_54A600* graphics=unit->graphics;Point_54A600 result;result.x=_mm_cvtss_f32(_mm_add_ss(OffsetX_54A600(graphics,scale),x));result.y=_mm_cvtss_f32(_mm_add_ss(y,Fixed_54A600(OffsetY_54A600(graphics),scale)));return static_cast<const Point_54A600&>(result);}

