#include <new>

class Allocator_14066BA30
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Owner_1401F2170
{
    Owner_1401F2170(void* pFirst, void* pSecond);   // 0x00000001401F2170
};

// Allocates a 0x108-byte object (4-byte aligned) and constructs it.
// 0x000000014066BA30
void* sub_000000014066BA30(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_14066BA30*>((char*)&g_0000000141A87F18)->Alloc(0x108, 4);
    if (pMemory)
        return ((void*)new (pMemory) Owner_1401F2170(pArg1, pArg2));
    return nullptr;
}
