#include <intrin.h>
struct Item{virtual void Destroy(int);volatile long uses;};
using Free_0000000140614050=void(*)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
struct Array_1409336B0{Item**data;unsigned size,cap;void Clear();};
// Non-original reverse-offset count view; exact signed negation/32-bit count contract inferred from entry.
// 0x00000001409336B0
void Array_1409336B0::Clear(){auto self=this;unsigned count=self->size;auto end=self->data+count;for(long long i=static_cast<int>(0u-count);i<0;++i){auto item=end[i];if(item&&_InterlockedExchangeAdd(&item->uses,-1)==1){item->Destroy(0);if(g_0000000141DE7278)g_0000000141DE7278(item,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(item,0);}}self->size=0;}

