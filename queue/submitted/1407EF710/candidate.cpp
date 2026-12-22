#include <atomic>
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
struct Node_7EF8F0 : Shared_0000000140614050
{
    SharedRef_0000000140614050 previous, next;
};
struct Node_1407EFD90;
void sub_00000001407EF8F0(Node_1407EFD90* p);   // 0x00000001407EF8F0

extern const char g_0000000141756128[];   // 0x0000000141756128

// A shared reference that releases its object when it goes.
struct OwnedRef_1407EF710
{
    Shared_0000000140614050* p;
    ~OwnedRef_1407EF710() { Release_7EF8F0(p); }
};

// A node of the shared ring (the layout of Node_7EF8F0).
struct RingNode_1407EF710
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    OwnedRef_1407EF710 previous;            // 0x10
    OwnedRef_1407EF710 next;                // 0x18

    ~RingNode_1407EF710();
};

// Destructor body: unlinks the node from its ring, then drops its references to both neighbours.
// 0x00000001407EF710
RingNode_1407EF710::~RingNode_1407EF710()
{
    pVtbl = g_0000000141756128;
    sub_00000001407EF8F0(reinterpret_cast<Node_1407EFD90*>(this));
}
