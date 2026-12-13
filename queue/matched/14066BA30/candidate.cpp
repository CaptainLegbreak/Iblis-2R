class Allocator_14066BA30
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

void* sub_00000001401F2170(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001401F2170

// Allocates a 0x108-byte object (4-byte aligned) and constructs it.
// 0x000000014066BA30
void* sub_000000014066BA30(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_14066BA30*>(g_0000000141A87F18)->Alloc(0x108, 4);
    if (pMemory)
        return sub_00000001401F2170(pMemory, pArg1, pArg2);
    return nullptr;
}
