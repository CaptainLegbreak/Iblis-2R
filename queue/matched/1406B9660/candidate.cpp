#include <new>

struct sub_00000001406B9660_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct sub_00000001406B8CB0_Object;
struct Object_1406B8CB0
{
    Object_1406B8CB0(void* pArg1, void* pArg2);   // 0x00000001406B8CB0
};

// 0x00000001406B9660
sub_00000001406B8CB0_Object* sub_00000001406B9660(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B9660_Heap*>((char*)&g_0000000141A87F18)->Alloc(0xBD0, 4);
    if (pMemory)
        return ((sub_00000001406B8CB0_Object*)new (pMemory) Object_1406B8CB0(pFirst, pSecond));
    return nullptr;
}
