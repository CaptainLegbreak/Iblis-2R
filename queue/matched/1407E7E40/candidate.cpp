// non-original: a four-vector value constructor models the observed load-before-store block operation.
#include <string.h>
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 {float a[4];} __m128;
extern "C" __m128 _mm_loadu_ps(const float*);
extern "C" void _mm_storeu_ps(float*,__m128);
struct Block64_1407E7E40 {__m128 a,b,c,e;Block64_1407E7E40(__m128 b_,__m128 a_,__m128 e_,__m128 c_):a(a_),b(b_),c(c_),e(e_) {}};
// Copies aligned forward-safe ranges using wide blocks and scalar tails.
// 0x00000001407E7E40
void sub_00000001407E7E40(void* dest,const void* source,long long length){if(dest==source)return;char* d=(char*)dest;const char* s=(const char*)source;long long diff=s-d;
 bool safe=(diff>=0);safe|=(diff>=length);safe|=(-diff>=length);bool eligible=(((diff|(long long)d)&15)==0)&safe;if(eligible){char* limit=d+length-64;while(d<=limit){Block64_1407E7E40 block(_mm_loadu_ps((const float*)(s+16)),_mm_loadu_ps((const float*)s),_mm_loadu_ps((const float*)(s+48)),_mm_loadu_ps((const float*)(s+32)));_mm_storeu_ps((float*)d,block.a);_mm_storeu_ps((float*)(d+16),block.b);_mm_storeu_ps((float*)(d+32),block.c);_mm_storeu_ps((float*)(d+48),block.e);d+=64;s+=64;}limit+=56;while(d<=limit){*(unsigned long long*)d=*(const unsigned long long*)s;d+=8;s+=8;}limit+=4;while(d<=limit){*(unsigned*)d=*(const unsigned*)s;d+=4;s+=4;}if((length&3)>=2){unsigned short value=*(const unsigned short*)s;s+=2;*(unsigned short*)d=value;d+=2;}if(length&1)*d=*s;}else memcpy(d,s,length);}
