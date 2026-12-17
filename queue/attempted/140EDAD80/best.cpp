#include <xmmintrin.h>
struct Vector_EDAD80{float x,y,z;};
extern float g_0000000142068548; // 0x0000000142068548
extern float g_00000001426219F0; // 0x00000001426219F0
// non-original: qualified selected-corner reads preserve the actual three fresh source reads in each of eight iterations; origin/axis snapshots remain ordinary reads.
// Non-original inferred projected-bounds sampling. All8 corners contribute an ordered scalar dot beginning at+0; hardware min/max preserve observed NaN/operand semantics, not fmin/fmax assumptions. Count conversion widens unsigned32 to64 before scalar float conversion.
// 0x0000000140EDAD80
void sub_0000000140EDAD80(unsigned int count,float step,const volatile Vector_EDAD80*bounds,const Vector_EDAD80*origin,const Vector_EDAD80*axis,unsigned int*outCount,float*outStep){float ox=origin->x,oy=origin->y,oz=origin->z;float ax=axis->x,ay=axis->y,az=axis->z;auto low=_mm_load_ss(&g_0000000142068548);auto high=_mm_load_ss(&g_00000001426219F0);for(unsigned int i=0;i<8;++i){float dot=0.f;dot+=(ox-bounds[(unsigned long long)i&1].x)*ax;dot+=(oy-bounds[(i>>1)&1].y)*ay;dot+=(oz-bounds[(i>>2)&1].z)*az;auto value=_mm_set_ss(dot);high=_mm_max_ss(high,value);low=_mm_min_ss(low,value);}float extent=_mm_cvtss_f32(high)-_mm_cvtss_f32(low);*outCount=count;*outStep=extent/(float)(unsigned long long)count;if(step>0.f){int needed=(int)(extent/step);if(needed<1)needed=1;if((unsigned int)needed<count){*outStep=step;*outCount=(unsigned)needed;}}}

