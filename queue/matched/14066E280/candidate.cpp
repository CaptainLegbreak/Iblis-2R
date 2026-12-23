class Allocator_14066E280
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* Object_14066E350(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066E350

// Allocates a 0x168-byte object (4-byte aligned) and constructs it.
// 0x000000014066E280
void* sub_000000014066E280(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_14066E280*>((char*)&g_0000000141A87F18)->Alloc(0x168, 4);
    if (pMemory)
        return Object_14066E350(pMemory, pArg1, pArg2);
    return nullptr;
}
