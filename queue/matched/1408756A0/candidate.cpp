#include <emmintrin.h>


#include <cmath>
float sub_00000001414F7C00(float,float*); // 0x00000001414F7C00
extern const float g_0000000141735EA4; // 0x0000000141735EA4
extern const float g_0000000141735860; // 0x0000000141735860
struct Wave_1408756A0 {const float* phase;const float* amplitude;};
// non-original: inferred periodic triangle threshold followed by cubic smoothstep.
// 0x00000001408756A0
float sub_00000001408756A0(Wave_1408756A0* self,float time){
 float integral;
 float value=sub_00000001414F7C00(time+*self->phase,&integral);const float top=1.f;
 value=value+value-1.f;
 value=fabsf(value);
 value=((value+value-1.f)* *self->amplitude-g_0000000141735EA4)*g_0000000141735860;
 const float valueHome=value;
 // Non-original volatile-qualified selected read preserves observed CMOVBE pointer clamp and NaN propagation; homes themselves are ordinary floats.
float clamped=0.f;if(value<0.f)clamped=0.f;else{const volatile float*selected=value>1.f?&top:&valueHome;clamped=*selected;}
 return (3.f-(clamped+clamped))*(clamped*clamped);
}


