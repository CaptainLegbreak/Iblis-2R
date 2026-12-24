// The dynamic initializer of a two-element global array: each element is constructed, the array is then
// zero-initialized, and its destructor is registered with atexit.
#include <cstring>

extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

struct Slot_140057870
{
    void* pValue;
};

void* sub_00000001402DCFB0(void* pObject);   // 0x00000001402DCFB0
void __cdecl sub_000000014154A130();   // 0x000000014154A130
struct __declspec(align(16)) Slots_140057870
{
    Slot_140057870 aSlots[2];
};

extern Slots_140057870 g_00000001425322D0;   // 0x00000001425322D0

// 0x0000000140057870
int sub_0000000140057870()
{
    Slot_140057870* pSlot = g_00000001425322D0.aSlots;
    for (unsigned long long nCount = 2; nCount != 0; --nCount)
    {
        sub_00000001402DCFB0(pSlot);
        ++pSlot;
    }
    memset(&g_00000001425322D0, 0, sizeof(g_00000001425322D0));
    return atexit(sub_000000014154A130);
}
