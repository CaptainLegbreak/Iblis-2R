#include <string.h>
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
using U64=unsigned long long;
typedef void (*FreeHook_14076F9C0)(void* pMemory);
extern FreeHook_14076F9C0 g_0000000141EF86A0;   // 0x0000000141EF86A0
inline void Free(void*p){auto hook=g_0000000141EF86A0;if(hook)hook(p);else sub_0000000140BB4BD0()->Free(p);}
struct Vec3{float x,y;volatile unsigned z;};
#pragma pack(push,4)
struct Owner{void*a,*b,*c,*d;Vec3 position;U64 first,second;unsigned last;};
#pragma pack(pop)
// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14076F9C0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// non-original: the actual third component member is qualified to preserve the observed stack scalar initialization phase; packed4 tail fields reflect actual unaligned2C/34 offsets.
// The __restrict is non-original too: nothing else points at the owner's members here.
// 0x000000014076F9C0
void sub_000000014076F9C0(Owner* __restrict self){ DroppedBuffer_14076F9C0(3);Free(self->a);Free(self->b);Free(self->c);Free(self->d);self->position=Vec3{0,0,0};memset(&self->a,0,8);memset(&self->b,0,8);memset(&self->c,0,8);memset(&self->d,0,8);memset(&self->first,0,8);memset(&self->second,0,8);memset(&self->last,0,4);}
