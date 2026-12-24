#include <new>

class Allocator_140C43950
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_140C43260
{
    Object_140C43260(void* pArg1, void* pArg2);   // 0x0000000140C43260
};

// Allocates a 0xAD0-byte object (4-byte aligned) and constructs it.
// 0x0000000140C43950
void* sub_0000000140C43950(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_140C43950*>((char*)&g_0000000141998D18)->Alloc(0xAD0, 4);
    if (pMemory)
        return ((void*)new (pMemory) Object_140C43260(pArg1, pArg2));
    return nullptr;
}
