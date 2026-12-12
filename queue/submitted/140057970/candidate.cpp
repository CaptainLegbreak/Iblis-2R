// The dynamic initializer of a two-element global array: each element is constructed, the array is then
// zero-initialized, and its destructor is registered with atexit.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" int __cdecl atexit(void (__cdecl* pfnExit)());

struct Slot_140057970
{
    void* pValue;
};

void* sub_00000001403264A0(void* pObject);   // 0x00000001403264A0
void __cdecl sub_00000001415D8950();   // 0x00000001415D8950
struct __declspec(align(16)) Slots_140057970
{
    Slot_140057970 aSlots[2];
};

extern Slots_140057970 g_0000000142621E30;   // 0x0000000142621E30

// 0x0000000140057970
int sub_0000000140057970()
{
    Slot_140057970* pSlot = g_0000000142621E30.aSlots;
    for (unsigned long long nCount = 2; nCount != 0; --nCount)
    {
        sub_00000001403264A0(pSlot);
        ++pSlot;
    }
    memset(&g_0000000142621E30, 0, sizeof(g_0000000142621E30));
    return atexit(sub_00000001415D8950);
}
