#include <atomic>
#include <intrin.h>
#include <intrin.h>
using Free_00000001405A5060 = void (*)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**);               // 0x0000000140771F10
struct Shared_00000001405A5060
{
    virtual void Destroy(int);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060*, Shared_00000001405A5060*); // 0x00000001405AD780
inline void Release_7EF8F0(Shared_00000001405A5060* p)
{
    if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
    {
        p->Destroy(0);
        auto free = g_0000000141CF8068;
        if (free)
            free(p, 0);
        else
            reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(p, 0);
    }
}
struct LocalRef_7EF8F0
{
    Shared_00000001405A5060* p;
    LocalRef_7EF8F0(const SharedRef_00000001405A5060& ref)
        : p(ref.pShared)
    {
        if (p)
            (++(*(std::atomic<int>*)(&p->nRefs)));
    }
    ~LocalRef_7EF8F0()
    {
        Release_7EF8F0(p);
    }
};
struct Node_7EF8F0 : Shared_00000001405A5060
{
    SharedRef_00000001405A5060 previous, next;
};
// Non-original shared-ring unlink with genuine retained shared-reference temporaries. Two-argument fallback cast is observed free-hook ABI adaptation, canonical declaration retained.
// 0x000000014077E7D0
void sub_000000014077E7D0(Node_7EF8F0* p)
{
    LocalRef_7EF8F0 next(p->next), previous(p->previous);
    sub_00000001405AD780(&p->next, nullptr);
    sub_00000001405AD780(&p->previous, nullptr);
    if (next.p)
        sub_00000001405AD780(&static_cast<Node_7EF8F0*>(next.p)->previous, previous.p);
    if (previous.p)
        sub_00000001405AD780(&static_cast<Node_7EF8F0*>(previous.p)->next, next.p);
}
