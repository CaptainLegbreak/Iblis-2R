
## 2r-lanes0406-esk (esk), 2026-12-16 22:48:28

253 B/6 differing bytes solely +53..58 store scheduling: ours capacity store then MOV RCX,RAX; native reverse. Genuine pinned std array-new and inline engine operator new[] reproduce MUL4/CMOVO, every remaining instruction and referenced constant4. constexpr max a>=b?a:b + std::min(...greater_equal) fixes native tie/reference choices; standard max10 differences, comparison functor9. Capturing capacity or passing widened/generic allocation helper proves positive range and removes overflow block222 B; assignment expression remains6; volatile store/read variants229/13diff; explicit _umul128228. One marker parser collision on direct operator new[] call fixed by multiline signature, not compiler discrepancy. Need preserve opaque field-read range while moving count register before store, no arbitrary dead stores. Non-original reference tie selectors/allocator view labelled.

Compatibility provenance: mandatory guarded original-image runner SHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c, recovered pages excluded; compiler flags unchanged, no game execution.

```cpp
#include <algorithm>
#include <stddef.h>
#include <string.h>
struct IAllocator_735FB0 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator_735FB0 {const void* table;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator_735FB0 g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator_735FB0* g_0000000141F2E780; // 0x0000000141F2E780
extern const int g_0000000141656A0C=4; // 0x0000000141656A0C
inline IAllocator_735FB0* GetAllocator_735FB0(){if(!g_0000000141F2E780){g_0000000141F2E6B8.table=g_0000000141788AB8;g_0000000141F2E780=(IAllocator_735FB0*)&g_0000000141F2E6B8;}return g_0000000141F2E780;}
// Non-original unit-local allocator definition models the observed inlined global array allocation.
__forceinline void* operator new[](size_t n){auto allocator=GetAllocator_735FB0();if(!n)n=1;return allocator->Allocate(n,16);}
// Non-original max reference selection spells the observed tie choice.
template<class T> constexpr const T& Max_735FB0(const T& a,const T& b) noexcept {return a>=b?a:b;}
struct Array_140735FB0 {int* data;int count,capacity;};
// Grows an integer array with a minimum capacity of four.
// 0x0000000140735FB0
void sub_0000000140735FB0(Array_140735FB0* p,int required){if(p->capacity<required){int doubled=p->capacity*2;auto old=p->data;const int& capacity=std::min(Max_735FB0(doubled,required),g_0000000141656A0C,std::greater_equal<int>());p->capacity=capacity;p->data=new int[p->capacity];if(old){memcpy(p->data,old,(unsigned long long)p->count*4);GetAllocator_735FB0()->Free(old);}}}

```
