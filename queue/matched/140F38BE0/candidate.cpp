#include <emmintrin.h>
#include <stdint.h>
struct Range_FBCEB0{unsigned int* data;unsigned int count;};
// Non-original explicit SIMD reconstruction of observed aligned and unaligned validation phases.
// 0x0000000140F38BE0
bool sub_0000000140F38BE0(Range_FBCEB0* range){unsigned int* p=range->data;if(!p||!range->count)return true;unsigned int value=*p;uintptr_t end=(uintptr_t)p+(unsigned int)(range->count*4);__m128i expected=_mm_set1_epi32(value);uintptr_t limit=end-32;if(((unsigned char)(uintptr_t)p&15)==0){while((uintptr_t)p<=limit){__m128i a=_mm_castps_si128(_mm_load_ps((float*)p));__m128i b=_mm_castps_si128(_mm_load_ps((float*)(p+4)));a=_mm_cmpeq_epi32(a,expected);b=_mm_cmpeq_epi32(b,expected);if(_mm_movemask_ps(_mm_and_ps(_mm_castsi128_ps(b),_mm_castsi128_ps(a)))!=15)return false;p+=8;}}else{while((uintptr_t)p<=limit){__m128i a=_mm_castps_si128(_mm_loadu_ps((float*)p));__m128i b=_mm_castps_si128(_mm_loadu_ps((float*)(p+4)));a=_mm_cmpeq_epi32(a,expected);b=_mm_cmpeq_epi32(b,expected);if(_mm_movemask_ps(_mm_and_ps(_mm_castsi128_ps(b),_mm_castsi128_ps(a)))!=15)return false;p+=8;}}while((uintptr_t)p<end){if(*p!=value)return false;++p;}return true;}

