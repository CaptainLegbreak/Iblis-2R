#include <atomic>
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
    ~SharedRef_00000001405A5060()
    {
        Shared_00000001405A5060* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Node_7EF8F0;
void sub_000000014077E7D0(Node_7EF8F0* p);   // 0x000000014077E7D0
extern const void* const g_0000000141669000[];   // 0x0000000141669000

struct Node_14077E5F0
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08
    SharedRef_00000001405A5060 tFirst;      // 0x10
    SharedRef_00000001405A5060 tSecond;     // 0x18

    ~Node_14077E5F0();
};

// 0x000000014077E5F0
Node_14077E5F0::~Node_14077E5F0()
{
    pVtbl = g_0000000141669000;
    sub_000000014077E7D0((Node_7EF8F0*)this);
}
