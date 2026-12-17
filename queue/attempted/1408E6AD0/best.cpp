#include <emmintrin.h>
#include <algorithm>
#include <functional>
#include <cmath>
#include <intrin.h>
float sub_0000000141586320(float,float*); // 0x0000000141586320
extern const float g_0000000141822B64; // 0x0000000141822B64
extern const float g_0000000141822520; // 0x0000000141822520
struct Wave_1408E6AD0 {const float* phase;const float* amplitude;};
// non-original: inferred periodic triangle threshold followed by cubic smoothstep.
// 0x00000001408E6AD0
float sub_00000001408E6AD0(Wave_1408E6AD0* self,float time){
 float integral;
 float value=sub_0000000141586320(time+*self->phase,&integral);
 value=value+value-1.f;
 value=fabsf(value);
 value=((value+value-1.f)* *self->amplitude-g_0000000141822B64)*g_0000000141822520;
 float top=1.f;
  float clamped=0.f;
 if(!(value<0.f)){
  const float* selected=_mm_comile_ss(_mm_set_ss(value),_mm_set_ss(top))?&value:&top;
  // non-original: explicit SSE ordered comparison models the observed pointer-selected clamp.
  clamped=*selected;
 }
 return (3.f-(clamped+clamped))*(clamped*clamped);
}




