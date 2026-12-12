extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)
struct Obj { void* p0; void* p8; __int64 n10; void* p18; bool b20; long volatile lock; };

// 0x0000000140791420
void sub_0000000140791420(Obj* o)
{
    o->p0 = 0;
    o->p8 = 0;
    o->n10 = -1;
    o->p18 = 0;
    o->b20 = true;
    _InterlockedExchange(&o->lock, 0);
}
