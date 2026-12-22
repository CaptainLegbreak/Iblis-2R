#include <atomic>
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
    ~SharedRef_0000000140614050()
    {
        Shared_0000000140614050* p = pShared;
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct Node_7EF8F0;
void sub_00000001407EF8F0(Node_7EF8F0* p);   // 0x00000001407EF8F0
extern const void* const g_0000000141756128[];   // 0x0000000141756128

struct Node_1407EF710
{
    const void* const* pVtbl;               // 0x00
    void* p08;                              // 0x08
    SharedRef_0000000140614050 tFirst;      // 0x10
    SharedRef_0000000140614050 tSecond;     // 0x18

    ~Node_1407EF710();
};

// 0x00000001407EF710
Node_1407EF710::~Node_1407EF710()
{
    pVtbl = g_0000000141756128;
    sub_00000001407EF8F0((Node_7EF8F0*)this);
}
