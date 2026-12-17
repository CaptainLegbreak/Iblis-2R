#include <xmmintrin.h>


// Inferred strided2-component vector length kernel; vector and scalar IEEE accumulation orders follow observed operations.
// 0x0000000140EC51D0
void sub_0000000140EC51D0(char*out,unsigned outStride,const char*input,unsigned inStride,unsigned count){auto end=out+outStride*count;auto totalEnd=end;if(count>=4&&inStride==8&&outStride==4){end-=16;while(out<=end){auto a=_mm_loadu_ps(reinterpret_cast<const float*>(input));auto b=_mm_loadu_ps(reinterpret_cast<const float*>(input+16));input+=32;a=_mm_mul_ps(a,a);b=_mm_mul_ps(b,b);auto hi=_mm_shuffle_ps(a,b,0xDD);auto lo=_mm_shuffle_ps(a,b,0x88);_mm_storeu_ps(reinterpret_cast<float*>(out),_mm_sqrt_ps(_mm_add_ps(hi,lo)));out+=16;}}while(out<totalEnd){auto x=*reinterpret_cast<const float*>(input);auto y=*reinterpret_cast<const float*>(input+4);input+=inStride;float sum=0;sum+=x*x;sum+=y*y;_mm_store_ss(reinterpret_cast<float*>(out),_mm_sqrt_ss(_mm_set_ss(sum)));out+=outStride;}}





