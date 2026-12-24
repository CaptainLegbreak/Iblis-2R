#include <intrin.h>
struct Item{virtual void Destroy(int);volatile long uses;};
using Free_00000001405A5060=void(*)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**); // 0x0000000140771F10
struct Array_1408C1E40{Item**data;unsigned size,cap;void Clear();};
// Non-original reverse-offset count view; exact signed negation/32-bit count contract inferred from entry.
// 0x00000001408C1E40
void Array_1408C1E40::Clear(){auto self=this;unsigned count=self->size;auto end=self->data+count;for(long long i=static_cast<int>(0u-count);i<0;++i){auto item=end[i];if(item&&_InterlockedExchangeAdd(&item->uses,-1)==1){item->Destroy(0);if(g_0000000141CF8068)g_0000000141CF8068(item,0);else reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(item,0);}}self->size=0;}

