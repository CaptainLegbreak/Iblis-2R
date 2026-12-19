#include <emmintrin.h>
#include <stdint.h>
// Non-original explicit SSE2 fill view of the observed alignment/bulk/tail phases.
// 0x0000000140805980
void sub_0000000140805980(unsigned long long* begin,unsigned long long value,unsigned int count){int aligned=((uintptr_t)begin&7)==0;int enough=count>=4;unsigned long long* end=begin+count;if(aligned&enough){while(((uintptr_t)begin&15)&&begin<end){*begin++=value;}__m128i low=_mm_cvtsi32_si128((int)value);__m128i high=_mm_cvtsi32_si128((int)(value>>32));__m128i v=_mm_unpacklo_epi32(low,high);v=_mm_unpacklo_epi64(v,v);unsigned long long* savedEnd=end;end-=4;while(begin<=end){_mm_storeu_ps((float*)begin,_mm_castsi128_ps(v));_mm_storeu_ps((float*)(begin+2),_mm_castsi128_ps(v));begin+=4;}end=savedEnd;}while(begin<end){*begin++=value;}}

