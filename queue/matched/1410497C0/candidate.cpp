#include <new>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
struct Object_141049CA0
{
    Object_141049CA0();   // 0x0000000141049CA0
};

// 0x00000001410497C0
void* sub_00000001410497C0()
{
    void* pMemory;
    if (g_0000000141DE7268)
    {
        pMemory = g_0000000141DE7268(0x68, 8, 0);
    }
    else
    {
        pMemory = sub_00000001407E2F70(0x68, 8, 0);
    }
    if (pMemory)
    {
        return ((void*)new (pMemory) Object_141049CA0());
    }
    return nullptr;
}
