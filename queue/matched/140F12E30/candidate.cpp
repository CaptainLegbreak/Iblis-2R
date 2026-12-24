#include <atomic>
#include <intrin.h>
#include <intrin.h>
using Free_00000001405A5060 = void (*)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**);               // 0x0000000140771F10
struct Body
{
    virtual void Destroy(int);
    volatile long refs;
};
struct Ref
{
    Body* p;
    ~Ref()
    {
        auto body = p;
        if (body && ((*(std::atomic<int>*)(&body->refs))--) == 1)
        {
            body->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(body, 0);
            else
                reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(body, 0);
        }
    }
};
struct Owner
{
    Ref first, second;
    ~Owner();
};
// non-original: explicit Win64 free-hook fallback view preserves canonical pointer-only declaration and observed zero flags. Actual owning members destroy in reverse declaration order.
// 0x0000000140F12E30
Owner::~Owner()
{
}
