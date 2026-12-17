#include <emmintrin.h>
struct Buffer{const unsigned char* data;unsigned count;};
// 0x0000000140F0F740
bool sub_0000000140F0F740(const Buffer* self){auto p=self->data;if(!p)return false;unsigned n=self->count;if(!n)return false;unsigned char first=*p;unsigned fill=first?~0u:0u;auto end=p+n;auto limit=reinterpret_cast<unsigned long long>(end);if(n>=32){limit-=32;auto value=_mm_set1_epi32(fill);while(reinterpret_cast<unsigned long long>(p)<=limit){auto firstVector=_mm_loadu_ps(reinterpret_cast<const float*>(p));auto secondVector=_mm_loadu_ps(reinterpret_cast<const float*>(p+16));auto a=_mm_cmpeq_epi32(value,_mm_castps_si128(firstVector));auto b=_mm_cmpeq_epi32(_mm_castps_si128(secondVector),value);if(_mm_movemask_ps(_mm_and_ps(_mm_castsi128_ps(b),_mm_castsi128_ps(a)))!=15)return false;p+=32;}}limit=reinterpret_cast<unsigned long long>(end)-4;while(reinterpret_cast<unsigned long long>(p)<=limit){if(*reinterpret_cast<const unsigned*>(p)!=fill)return false;p+=4;}while(p<end){if(*p!=first)return false;++p;}return true;}


