#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <string.h>
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
extern void*g_00000001417BF890[]; // 0x00000001417BF890
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct Owner_1115D70{char pad[0x390];void*queue;void*lock;};
struct Capture_1115D70{Owner_1115D70*owner;bool*result;void*arg;Capture_1115D70(Owner_1115D70*p,bool*r,void*a):owner(p),result(r),arg(a){} Capture_1115D70(const Capture_1115D70&other){auto first=_mm_loadu_ps((const float*)&other);auto last=_mm_load_sd((const double*)&other.arg);_mm_storeu_ps((float*)this,first);_mm_store_sd((double*)&arg,last);}};
struct Callable_1115D70{void**vptr;char capture[32];};
using Invoke_1115D70=void(*)(void*,void*);using Destroy_1115D70=void(*)(void*,int);
inline void* Target_1115D70(Callable_1115D70*p){return (*(unsigned char*)p&1)?(void*)(*(unsigned long long*)p&~1ull):p;}
// Callable inline extent40 agrees with the proven clone inline-size limit in14099CA90; capture uses24 of32 payload bytes.
// Non-original explicit 16+8 capture copy reflects native vector/scalar copy and retains all24 payload bytes.
// Non-original explicit tagged-callable ABI model with actual three-value capture layout from verified111BB90.
// 0x0000000141115D70
bool sub_0000000141115D70(Owner_1115D70*p,void*arg){bool result=false;alignas(16) Capture_1115D70 capture{p,&result,arg};Callable_1115D70 callable;new(callable.capture) Capture_1115D70(static_cast<const Capture_1115D70&>(capture));callable.vptr=g_00000001417BF890;AcquireSRWLockExclusive(&p->lock);auto target=Target_1115D70(&callable);reinterpret_cast<Invoke_1115D70>((*reinterpret_cast<void***>(target))[1])(target,p->queue);ReleaseSRWLockExclusive(&p->lock);target=Target_1115D70(&callable);if(target){reinterpret_cast<Destroy_1115D70>((*reinterpret_cast<void***>(target))[0])(target,0);sub_000000014005F1C0((Tagged14005F1C0*)&callable);}return result;}





