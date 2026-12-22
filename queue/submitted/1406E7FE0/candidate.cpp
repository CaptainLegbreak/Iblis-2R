#include <atomic>
#include <intrin.h>
#include <intrin.h>
struct RefCount_14090FB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses, nWeaks;
};
struct Weak_1406E7FE0
{
    void* p;
    RefCount_14090FB40* c;
    Weak_1406E7FE0& operator=(Weak_1406E7FE0&& o)
    {
        auto v = o.p;
        auto q = o.c;
        o.c = nullptr;
        auto old = c;
        p = v;
        c = q;
        if (old && (*(std::atomic<int>*)(&old->nWeaks)).fetch_sub(1) == 1)
            old->DeleteThis();
        return *this;
    }
    ~Weak_1406E7FE0()
    {
        auto q = c;
        if (q)
        {
            long n = _InterlockedExchangeAdd(&q->nWeaks, -1);
            if (n - 1 == 0)
                q->DeleteThis();
        }
    }
};
struct Array_1406E7FE0
{
    Weak_1406E7FE0* p;
    long long n;
    Weak_1406E7FE0* Erase(Weak_1406E7FE0*);
};
inline void Assign_1406E7FE0(Weak_1406E7FE0* d, Weak_1406E7FE0* s)
{
    auto q = s->c;
    auto v = s->p;
    s->c = nullptr;
    auto old = d->c;
    d->p = v;
    d->c = q;
    if (old && (*(std::atomic<int>*)(&old->nWeaks)).fetch_sub(1) == 1)
        old->DeleteThis();
}
// 0x00000001406E7FE0
Weak_1406E7FE0* Array_1406E7FE0::Erase(Weak_1406E7FE0* p)
{
    auto last = this->p + (this->n - 1);
    if (p != last)
        Assign_1406E7FE0(p, last);
    --this->n;
    last->~Weak_1406E7FE0();
    return p;
}
