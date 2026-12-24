#include <chrono>
using Nanoseconds_140141750=std::chrono::duration<unsigned long long,std::nano>;
union _LARGE_INTEGER{long long QuadPart;};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER*);
typedef long long(*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
inline Nanoseconds_140141750 TIME_GetNanoseconds(){_LARGE_INTEGER counter;QueryPerformanceCounter(&counter);unsigned long long n=counter.QuadPart,f=g_0000000141C2D860();return Nanoseconds_140141750(n/f*1000000000)+Nanoseconds_140141750((n%f)*1000000000/f);}
// non-original: typed callback-table view expresses the observed invoke slot directly.
struct Callback_140141750;struct CallbackVtbl_140141750{void(*Destroy)(Callback_140141750*,int);unsigned char(*Invoke)(Callback_140141750*);};struct Callback_140141750{CallbackVtbl_140141750*vtbl;};
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
struct CallbackSlot_140141750{Tagged14005F1C0 tag;char buffer[32];Callback_140141750*Get(){return tag.bHeap?reinterpret_cast<Callback_140141750*>(tag.nValue&~1ull):reinterpret_cast<Callback_140141750*>(&tag);}bool operator()(){auto c=Get();return c->vtbl->Invoke(c)!=0;}};
struct Timer_140141750{void*pad;CallbackSlot_140141750 callback;Nanoseconds_140141750 deadline;int*counter;};
// 0x0000000140141750
unsigned char sub_0000000140141750(Timer_140141750*t){auto now=TIME_GetNanoseconds();if(now<t->deadline)return false;if(t->callback())return true;auto p=t->counter;int count=*p;if(count>=50)return true;++count;now+=Nanoseconds_140141750(40000000);*p=count;t->deadline=now;return false;}


