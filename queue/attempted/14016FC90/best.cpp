#include <chrono>
using Nanoseconds_14016FC90=std::chrono::duration<unsigned long long,std::nano>;
union _LARGE_INTEGER{long long QuadPart;};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);
typedef long long(*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
inline Nanoseconds_14016FC90 TIME_GetNanoseconds(){_LARGE_INTEGER counter;QueryPerformanceCounter(&counter);unsigned long long n=counter.QuadPart,f=g_0000000141D1CA38();return Nanoseconds_14016FC90(n/f*1000000000)+Nanoseconds_14016FC90((n%f)*1000000000/f);}
// non-original: typed callback-table view expresses the observed invoke slot directly.
struct Callback_14016FC90;struct CallbackVtbl_14016FC90{void(*Destroy)(Callback_14016FC90*,int);unsigned char(*Invoke)(Callback_14016FC90*);};struct Callback_14016FC90{CallbackVtbl_14016FC90*vtbl;};
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
struct CallbackSlot_14016FC90{Tagged14005F1C0 tag;char buffer[32];Callback_14016FC90*Get(){return tag.bHeap?reinterpret_cast<Callback_14016FC90*>(tag.nValue&~1ull):reinterpret_cast<Callback_14016FC90*>(&tag);}bool operator()(){auto c=Get();return c->vtbl->Invoke(c)!=0;}};
struct Timer_14016FC90{void*pad;CallbackSlot_14016FC90 callback;Nanoseconds_14016FC90 deadline;int*counter;};
// 0x000000014016FC90
unsigned char sub_000000014016FC90(Timer_14016FC90*t){auto now=TIME_GetNanoseconds();if(now<t->deadline)return false;if(t->callback())return true;auto p=t->counter;int count=*p;if(count>=50)return true;++count;now+=Nanoseconds_14016FC90(40000000);*p=count;t->deadline=now;return false;}


