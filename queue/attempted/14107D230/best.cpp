#include <emmintrin.h>
extern const unsigned int g_0000000141E2AF40[]; // 0x0000000141E2AF40
struct Packed_107D230{__m128i value;template<int I>unsigned long long Word()const{if(I%4==0){auto block=value;if(I>=4)block=_mm_srli_si128(value,8);return (unsigned long long)_mm_cvtsi128_si64(block);}return (unsigned short)_mm_extract_epi16(value,I);}};
float Float_107D230(unsigned long long);
struct Vec_107D230{__m128 value;Vec_107D230(float a,float b,float c,float d){value=_mm_set_ss(a);value=_mm_shuffle_ps(value,value,0xE1);value=_mm_move_ss(value,_mm_set_ss(b));value=_mm_shuffle_ps(value,value,0xC6);value=_mm_move_ss(value,_mm_set_ss(c));value=_mm_shuffle_ps(value,value,0x27);value=_mm_move_ss(value,_mm_set_ss(d));value=_mm_shuffle_ps(value,value,0x39);}};
// Non-original four-scalar value constructor assembles meaningful lanes via cyclic insertion, matching observed lane order.
// Non-original packed-half index/sign views and scalar-lane value vector model; intrinsic bit operations preserve NaN payloads.
// 0x000000014107D230
void sub_000000014107D230(const void*source,void*low,void*high){Packed_107D230 p{_mm_castps_si128(_mm_loadu_ps((const float*)source))};auto a=Float_107D230(p.Word<0>());auto b=Float_107D230(p.Word<1>());auto c=Float_107D230(p.Word<2>());auto d=Float_107D230(p.Word<3>());auto e=Float_107D230(p.Word<4>());auto f=Float_107D230(p.Word<5>());auto g=Float_107D230(p.Word<6>());auto h=Float_107D230(p.Word<7>());Vec_107D230 first(a,b,c,d),second(e,f,g,h);_mm_storeu_ps((float*)low,first.value);_mm_storeu_ps((float*)high,second.value);}


float Float_107D230(unsigned long long word){unsigned int bits=g_0000000141E2AF40[word&0x7FFF]|(((unsigned int)(unsigned short)word&~0x7FFFu)<<16);union{unsigned int bits;float value;}result{bits};return result.value;}



