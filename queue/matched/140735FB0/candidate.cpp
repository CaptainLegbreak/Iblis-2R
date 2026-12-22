// Source by chat 2r-lanes0406-esk (esk), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include <algorithm>
#include <stddef.h>
#include <string.h>
struct IAllocator {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator {const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
static DefaultAllocator g_DefaultAllocator; // 0x0000000141F2E6B8
static IAllocator* g_pAllocator; // 0x0000000141F2E780
extern const int g_0000000141656A0C=4; // 0x0000000141656A0C
inline IAllocator* GetAllocator_735FB0(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_0000000141788AB8;g_pAllocator=(IAllocator*)&g_DefaultAllocator;}return g_pAllocator;}
// Non-original unit-local allocator definition models the observed inlined global array allocation.
__forceinline void* operator new[](size_t n){auto allocator=GetAllocator_735FB0();if(!n)n=1;return allocator->Allocate(n,16);}
// Non-original max reference selection spells the observed tie choice.
template<class T> constexpr const T& Max_735FB0(const T& a,const T& b) noexcept {return a>=b?a:b;}
// Non-original allocation helper boundary models the inlined generic array allocator.
template<class T> __forceinline T* AllocateArray_735FB0(unsigned long long n){return new T[n];}
struct Array_140735FB0 {int* data;int count,capacity;};
// Grows an integer array with a minimum capacity of four.
// 0x0000000140735FB0
void sub_0000000140735FB0(Array_140735FB0* p,int required){if(p->capacity<required){int doubled=p->capacity*2;auto old=p->data;const int& capacity=std::min(Max_735FB0(doubled,required),g_0000000141656A0C,std::greater_equal<int>());p->capacity=capacity;p->data=AllocateArray_735FB0<int>(p->capacity);if(old){memcpy(p->data,old,(unsigned long long)p->count*4);GetAllocator_735FB0()->Free(old);}}}
