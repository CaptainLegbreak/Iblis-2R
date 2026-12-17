#include <cstring>
#include <xmmintrin.h>
extern const __m128 g_0000000141650EF0; // 0x0000000141650EF0
extern const __m128 g_0000000141650EA0; // 0x0000000141650EA0
#pragma pack(push,1)
struct State{float first[4],second[4];unsigned char kind;unsigned short flags;unsigned char flag;unsigned long long zeros;float x,y;unsigned sentinel,options;unsigned short shortZero;bool enabled;unsigned char flag3f;unsigned long long zero40,zero48;void* data;unsigned long long count,capacity,reserved;char inlineData[0x100];float zero170[4];unsigned char finalA,finalB;char tail[0xE];};
#pragma pack(pop)
// non-original: explicitly packed inferred options reset; fixed-size memsets preserve separate zero construction phases.
// 0x000000014063CF90
void sub_000000014063CF90(void*,State* p){std::memset(&p->flags,0,3);std::memset(&p->flag3f,0,1);std::memset(&p->count,0,0x138);auto first=g_0000000141650EF0,second=g_0000000141650EA0;std::memset(&p->zero48,0,8);std::memset(&p->zeros,0,8);std::memset(&p->shortZero,0,2);std::memset(&p->zero40,0,8);std::memset(&p->count,0,8);p->data=p->inlineData;p->capacity=0x8000000000000001ull;_mm_storeu_ps(p->first,first);p->kind=2;_mm_storeu_ps(p->second,second);p->x=1.f;p->y=1.f;p->sentinel=0xffffffff;p->options=0x10101;p->enabled=true;_mm_storeu_ps(p->zero170,_mm_setzero_ps());p->finalA=1;p->finalB=1;}

