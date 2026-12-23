class Allocator_14066FC50
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_00000001406708C0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001406708C0

// Allocates a 0x680-byte object (4-byte aligned) and constructs it.
// 0x000000014066FC50
void* sub_000000014066FC50(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_14066FC50*>((char*)&g_0000000141A87F18)->Alloc(0x680, 4);
    if (pMemory)
        return sub_00000001406708C0(pMemory, pArg1, pArg2);
    return nullptr;
}
