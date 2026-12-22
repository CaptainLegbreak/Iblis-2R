#include <atomic>
#include <intrin.h>
#include <intrin.h>
using Free_0000000140614050 = void (*)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**);               // 0x00000001407E3030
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
            if (g_0000000141DE7278)
                g_0000000141DE7278(body, 0);
            else
                reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(body, 0);
        }
    }
};
struct Owner
{
    Ref first, second;
    ~Owner();
};
// non-original: explicit Win64 free-hook fallback view preserves canonical pointer-only declaration and observed zero flags. Actual owning members destroy in reverse declaration order.
// 0x0000000140F97160
Owner::~Owner()
{
}
