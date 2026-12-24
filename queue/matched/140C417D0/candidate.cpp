class Allocator_140C417D0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_0000000140C3DB40(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140C3DB40

// Allocates a 0x2E8-byte object (4-byte aligned) and constructs it.
// 0x0000000140C417D0
void* sub_0000000140C417D0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_140C417D0*>((char*)&g_0000000141998D18)->Alloc(0x2E0, 4);
    if (pMemory)
        return sub_0000000140C3DB40(pMemory, pArg1, pArg2);
    return nullptr;
}
