class Allocator_140CBCA80
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_0000000140CB8D70(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140CB8D70

// Allocates a 0x2E8-byte object (4-byte aligned) and constructs it.
// 0x0000000140CBCA80
void* sub_0000000140CBCA80(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_140CBCA80*>((char*)&g_0000000141A87F18)->Alloc(0x2E8, 4);
    if (pMemory)
        return sub_0000000140CB8D70(pMemory, pArg1, pArg2);
    return nullptr;
}
