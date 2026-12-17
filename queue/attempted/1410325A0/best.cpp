#include <emmintrin.h>
struct sub_0000000141032140_Pair{void* pFirst;void* pSecond;};
// Verified empty pair body, private noinline boundary models actual preserved-register knowledge.
// 0x0000000141032140
static __declspec(noinline) sub_0000000141032140_Pair sub_0000000141032140(){return {};}
struct Rect_1410325A0{int a,b,c,d;};
struct Object_1410325A0{int unknown;Rect_1410325A0 input,output;float scale;};
// non-original: explicit scalar-lane vector construction reproduces observed ordered conversion and truncation.
// 0x00000001410325A0
void sub_00000001410325A0(Object_1410325A0* self){
 if(self->scale!=0.f){
  __m128 factor=_mm_set_ss(1.f/self->scale),zero=_mm_setzero_ps();
  __m128 x=_mm_mul_ss(_mm_cvtsi32_ss(zero,self->input.a),factor);
  __m128 y=_mm_mul_ss(_mm_cvtsi32_ss(zero,self->input.b),factor);
  __m128 z=_mm_mul_ss(_mm_cvtsi32_ss(zero,self->input.c),factor);
  __m128 w=_mm_mul_ss(_mm_cvtsi32_ss(zero,self->input.d),factor);
  x=_mm_shuffle_ps(x,x,0xE1);x=_mm_move_ss(x,y);x=_mm_shuffle_ps(x,x,0xC6);
  x=_mm_move_ss(x,z);x=_mm_shuffle_ps(x,x,0x27);x=_mm_move_ss(x,w);x=_mm_shuffle_ps(x,x,0x39);
  _mm_storeu_si128((__m128i*)&self->output,_mm_cvttps_epi32(x));
 }else{
  auto first=sub_0000000141032140();_mm_storeu_si128((__m128i*)&self->output,_mm_loadu_si128((const __m128i*)&first));
  auto second=sub_0000000141032140();_mm_storeu_si128((__m128i*)&self->input,_mm_loadu_si128((const __m128i*)&second));
 }
}
