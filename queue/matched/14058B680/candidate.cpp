#include <new>
#include <intrin.h>
struct String_140035890{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];};struct View_140111C30{const char*pText;unsigned long long nLength;};
String_140035890* sub_0000000140111C30(String_140035890*,const View_140111C30*); // 0x140111C30
union Storage_14057C900{unsigned long long nTagged;unsigned char aBuffer[0x48];};
Storage_14057C900* sub_000000014057C900(Storage_14057C900* pThis, const Storage_14057C900* pOther);   // 0x000000014057C900
struct Control_14058B680{void*v;volatile long strong;bool Lock(){long n=__iso_volatile_load32((const volatile int*)&strong);while(n){long old=_InterlockedCompareExchange(&strong,n+1,n);if(old==n)return true;n=old;}return false;}};
struct Weak_14058B680{void*ptr;Control_14058B680*control;Weak_14058B680(const Weak_14058B680&o):ptr(o.ptr),control(o.control){if(control&&!control->Lock())ptr=0;}};
struct Object_14058B680{char prefix[0xb8];unsigned char flag;char gap[7];Storage_14057C900 storage;void*ptr;Control_14058B680*control;int a,b;};
// non-original: inferred object member view; lock-loop follows observed weak-reference promotion.
// 0x14058B680
Object_14058B680* sub_000000014058B680(Object_14058B680*d,const Object_14058B680*s){sub_0000000140111C30((String_140035890*)d,(const View_140111C30*)s);d->flag=s->flag;sub_000000014057C900((Storage_14057C900*)&d->storage, (const Storage_14057C900*)&s->storage);new((void*)&d->ptr)Weak_14058B680(*(const Weak_14058B680*)&s->ptr);d->a=s->a;d->b=s->b;return d;}





