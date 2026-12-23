#include <new>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, unsigned long long nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268

void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, unsigned long long nFlags);   // 0x00000001407E2F70
struct Object_1407E98E0
{
    Object_1407E98E0();   // 0x00000001407E98E0
};

// 0x00000001407E9740
void sub_00000001407E9740()
{
    void* pObject;
    if (g_0000000141DE7268 != nullptr)
    {
        pObject = g_0000000141DE7268(0x60, 8, 0);
    }
    else
    {
        pObject = sub_00000001407E2F70(0x60, 8, 0);
    }
    if (pObject != nullptr)
    {
        new (pObject) Object_1407E98E0();
    }
}
