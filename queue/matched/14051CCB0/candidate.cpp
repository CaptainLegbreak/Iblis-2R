#include <new>
#include <intrin.h>
struct String_1400357E0{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];};struct View_1400F2880{const char*pText;unsigned long long nLength;};
String_1400357E0* sub_00000001400F2880(String_1400357E0*,const View_1400F2880*); // 0x1400F2880
union Storage_14050DEF0{unsigned long long nTagged;unsigned char aBuffer[0x48];};
Storage_14050DEF0* sub_000000014050DEF0(Storage_14050DEF0* pThis, const Storage_14050DEF0* pOther);   // 0x000000014050DEF0
struct Control_14051CCB0{void*v;volatile long strong;bool Lock(){long n=__iso_volatile_load32((const volatile int*)&strong);while(n){long old=_InterlockedCompareExchange(&strong,n+1,n);if(old==n)return true;n=old;}return false;}};
struct Weak_14051CCB0{void*ptr;Control_14051CCB0*control;Weak_14051CCB0(const Weak_14051CCB0&o):ptr(o.ptr),control(o.control){if(control&&!control->Lock())ptr=0;}};
struct Object_14051CCB0{char prefix[0xb8];unsigned char flag;char gap[7];Storage_14050DEF0 storage;void*ptr;Control_14051CCB0*control;int a,b;};
// non-original: inferred object member view; lock-loop follows observed weak-reference promotion.
// 0x14051CCB0
Object_14051CCB0* sub_000000014051CCB0(Object_14051CCB0*d,const Object_14051CCB0*s){sub_00000001400F2880((String_1400357E0*)d,(const View_1400F2880*)s);d->flag=s->flag;sub_000000014050DEF0((Storage_14050DEF0*)&d->storage, (const Storage_14050DEF0*)&s->storage);new((void*)&d->ptr)Weak_14051CCB0(*(const Weak_14051CCB0*)&s->ptr);d->a=s->a;d->b=s->b;return d;}





