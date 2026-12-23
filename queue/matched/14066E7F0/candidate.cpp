class Allocator_14066E7F0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_000000014066E8C0(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066E8C0

// Allocates a 0x1820-byte object (4-byte aligned) and constructs it.
// 0x000000014066E7F0
void* sub_000000014066E7F0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_14066E7F0*>((char*)&g_0000000141A87F18)->Alloc(0x1820, 4);
    if (pMemory)
        return sub_000000014066E8C0(pMemory, pArg1, pArg2);
    return nullptr;
}
