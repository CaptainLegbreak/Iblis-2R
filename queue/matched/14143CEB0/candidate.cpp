extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
class T {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06();
    virtual void Call(void* a, void* b, unsigned char c);
};
struct Holder { void* v; T* t; };
struct Closure { void* v; Holder* h; void** pp; unsigned char* flag; };

// 0x000000014143CEB0
void sub_000000014143CEB0(Closure* c, void** a)
{
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (c) pNone = 0; else pNone = (void*)(c); if (pNone) { _ReadWriteBarrier(); } }

    T* t = c->h->t; t->Call(*a, *c->pp, *c->flag);
}
