#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, unsigned long long nFlags);

extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060

void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, unsigned long long nFlags);   // 0x0000000140771E50
struct Object_1407787C0
{
    Object_1407787C0();   // 0x00000001407787C0
};

// 0x0000000140778620
void sub_0000000140778620()
{
    void* pObject;
    if (g_0000000141CF8060 != nullptr)
    {
        pObject = g_0000000141CF8060(0x60, 8, 0);
    }
    else
    {
        pObject = sub_0000000140771E50(0x60, 8, 0);
    }
    if (pObject != nullptr)
    {
        new (pObject) Object_1407787C0();
    }
}
