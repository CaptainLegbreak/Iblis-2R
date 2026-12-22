#include "D2Assert.h"
template <class T> struct OneMember { T v; };
struct _RTL_SRWLOCK{void*Ptr;};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern _RTL_SRWLOCK g_0000000141E11AF8; // 0x0000000141E11AF8
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E11A60; // 0x0000000141E11A60
void sub_0000000140BC8180(void*,char*); // 0x0000000140BC8180
struct Object{char gap[0xc];int kind;char gap10[8];unsigned a,b;char gap20[0x10];int state;int gap34;char*cached;};
inline void Set(Object*self,unsigned n){D2_ASSERT(self);const unsigned& nRef=n;
 OneMember<unsigned> value = { nRef<18?nRef:18 };bool invalidate=self->kind==2;self->a=value.v*8;self->b=value.v*8;if(invalidate){auto cache=self->cached;self->state=0;if(cache){AcquireSRWLockExclusive(&g_0000000141E11AF8);sub_0000000140BC8180(&g_0000000141E11A60,cache);ReleaseSRWLockExclusive(&g_0000000141E11AF8);}self->cached=nullptr;}}
// Non-original signed/public limit to unsigned setter boundary, actual cache invalidation.
// 0x0000000140097FE0
void sub_0000000140097FE0(Object*self,int n){if(n>0)Set(self,n<18?n:18);}

