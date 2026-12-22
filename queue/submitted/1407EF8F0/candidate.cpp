#include <atomic>
#include <intrin.h>
#include <intrin.h>
using Free_0000000140614050 = void (*)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**);               // 0x00000001407E3030
struct Shared_0000000140614050
{
    virtual void Destroy(int);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050*, Shared_0000000140614050*); // 0x000000014061D0E0
inline void Release_7EF8F0(Shared_0000000140614050* p)
{
    if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
    {
        p->Destroy(0);
        auto free = g_0000000141DE7278;
        if (free)
            free(p, 0);
        else
            reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(p, 0);
    }
}
struct LocalRef_7EF8F0
{
    Shared_0000000140614050* p;
    LocalRef_7EF8F0(const SharedRef_0000000140614050& ref)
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
struct Node_7EF8F0 : Shared_0000000140614050
{
    SharedRef_0000000140614050 previous, next;
};
// Non-original shared-ring unlink with genuine retained shared-reference temporaries. Two-argument fallback cast is observed free-hook ABI adaptation, canonical declaration retained.
// 0x00000001407EF8F0
void sub_00000001407EF8F0(Node_7EF8F0* p)
{
    LocalRef_7EF8F0 next(p->next), previous(p->previous);
    sub_000000014061D0E0(&p->next, nullptr);
    sub_000000014061D0E0(&p->previous, nullptr);
    if (next.p)
        sub_000000014061D0E0(&static_cast<Node_7EF8F0*>(next.p)->previous, previous.p);
    if (previous.p)
        sub_000000014061D0E0(&static_cast<Node_7EF8F0*>(previous.p)->next, next.p);
}
