class Allocator_14066C970
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* Base_1406B8CB0(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066CA40

// Allocates a 0xA88-byte object (4-byte aligned) and constructs it.
// 0x000000014066C970
void* sub_000000014066C970(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_14066C970*>((char*)&g_0000000141A87F18)->Alloc(0xA88, 4);
    if (pMemory)
        return Base_1406B8CB0(pMemory, pArg1, pArg2);
    return nullptr;
}
