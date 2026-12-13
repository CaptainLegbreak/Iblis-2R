class Allocator_14066C970
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

void* sub_000000014066CA40(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066CA40

// Allocates a 0xA88-byte object (4-byte aligned) and constructs it.
// 0x000000014066C970
void* sub_000000014066C970(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_14066C970*>(g_0000000141A87F18)->Alloc(0xA88, 4);
    if (pMemory)
        return sub_000000014066CA40(pMemory, pArg1, pArg2);
    return nullptr;
}
