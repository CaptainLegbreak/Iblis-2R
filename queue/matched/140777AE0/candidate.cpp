#include <new>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, void* pContext);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, void* pContext);   // 0x0000000140771E50
struct Object_140778060
{
    Object_140778060();   // 0x0000000140778060
};

// 0x0000000140777AE0
void* sub_0000000140777AE0()
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(0xC0, 8, nullptr) : sub_0000000140771E50(0xC0, 8, nullptr);
    if (pMemory != nullptr)
    {
        return ((void*)new (pMemory) Object_140778060());
    }
    return nullptr;
}
