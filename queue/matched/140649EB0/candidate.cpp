#include <new>

struct sub_0000000140649EB0_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct sub_0000000140649500_Object;
struct Object_140649500
{
    Object_140649500(void* pArg1, void* pArg2);   // 0x0000000140649500
};

// 0x0000000140649EB0
sub_0000000140649500_Object* sub_0000000140649EB0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_0000000140649EB0_Heap*>((char*)&g_0000000141998D18)->Alloc(0xBD0, 4);
    if (pMemory)
        return ((sub_0000000140649500_Object*)new (pMemory) Object_140649500(pFirst, pSecond));
    return nullptr;
}
