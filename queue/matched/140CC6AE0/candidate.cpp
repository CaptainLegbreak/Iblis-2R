class Allocator_140CC6AE0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_0000000140CC66D0(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140CC66D0

// Allocates a 0x958-byte object (4-byte aligned) and constructs it.
// 0x0000000140CC6AE0
void* sub_0000000140CC6AE0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_140CC6AE0*>((char*)&g_0000000141A87F18)->Alloc(0x958, 4);
    if (pMemory)
        return sub_0000000140CC66D0(pMemory, pArg1, pArg2);
    return nullptr;
}
