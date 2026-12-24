extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)
struct Obj { void* p0; void* p8; __int64 n10; void* p18; bool b20; long volatile lock; };

// 0x000000014071FE50
void sub_000000014071FE50(Obj* o)
{
    o->p0 = 0;
    o->p8 = 0;
    o->n10 = -1;
    o->p18 = 0;
    o->b20 = true;
    _InterlockedExchange(&o->lock, 0);
}
