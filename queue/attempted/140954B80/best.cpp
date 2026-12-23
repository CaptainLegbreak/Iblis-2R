#include <intrin.h>
extern char g_0000000141717B20[];   // 0x0000000141717B20
// iblis: differs vtable global used as Event vtable pointer
extern void* g_000000014175E370[];   // 0x000000014175E370
struct RefCount_140954B80
{
    void* pVTable;
    volatile long nRef;
};
struct Bound_140954B80
{
    void* p0;
    void* p8;
    RefCount_140954B80* p10;
    void* p18;
};
struct Event_140954B80
{
    void** pVTable;
    Bound_140954B80 tBound;
};
inline void MoveBound_140954B80(Bound_140954B80* pTo, Bound_140954B80* pFrom)
{
    pTo->p0 = pFrom->p0;
    pFrom->p0 = nullptr;
    _ReadWriteBarrier();
    pTo->p8 = pFrom->p8;
    RefCount_140954B80* p = pFrom->p10;
    pTo->p10 = p;
    if (p)
    {
        long old = p->nRef;
        while (old)
        {
            long prev = _InterlockedCompareExchange(&p->nRef, old + 1, old);
            if (prev == old)
                break;
            old = prev;
        }
        if (!old)
            pTo->p8 = nullptr;
    }
    pTo->p18 = pFrom->p18;
    pFrom->p18 = nullptr;
}
// 0x0000000140954B80
Event_140954B80* sub_0000000140954B80(Event_140954B80* pEvent, Bound_140954B80* pSource)
{
    pEvent->pVTable = (void**)g_0000000141717B20;
    MoveBound_140954B80(&pEvent->tBound, pSource);
    pEvent->pVTable = g_000000014175E370;
    return pEvent;
}
