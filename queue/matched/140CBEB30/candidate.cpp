#include <new>

class Allocator_140CBEB30
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_140CBE440
{
    Object_140CBE440(void* pArg1, void* pArg2);   // 0x0000000140CBE440
};

// Allocates a 0xAD0-byte object (4-byte aligned) and constructs it.
// 0x0000000140CBEB30
void* sub_0000000140CBEB30(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_140CBEB30*>((char*)&g_0000000141A87F18)->Alloc(0xAD0, 4);
    if (pMemory)
        return ((void*)new (pMemory) Object_140CBE440(pArg1, pArg2));
    return nullptr;
}
