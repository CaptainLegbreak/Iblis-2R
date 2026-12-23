#include <new>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
struct Object_141048A40
{
    Object_141048A40();   // 0x0000000141048A40
};

// 0x0000000141048370
void* sub_0000000141048370()
{
    void* pMemory;
    if (g_0000000141DE7268)
    {
        pMemory = g_0000000141DE7268(0x78, 8, 0);
    }
    else
    {
        pMemory = sub_00000001407E2F70(0x78, 8, 0);
    }
    if (pMemory)
    {
        return ((void*)new (pMemory) Object_141048A40());
    }
    return nullptr;
}
