#include <new>

class Allocator_1405FC0F0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Owner_1401AFA50
{
    Owner_1401AFA50(void* pFirst, void* pSecond);   // 0x00000001401AFA50
};

// Allocates a 0x108-byte object (4-byte aligned) and constructs it.
// 0x00000001405FC0F0
void* sub_00000001405FC0F0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_1405FC0F0*>((char*)&g_0000000141998D18)->Alloc(0x108, 4);
    if (pMemory)
        return ((void*)new (pMemory) Owner_1401AFA50(pArg1, pArg2));
    return nullptr;
}
