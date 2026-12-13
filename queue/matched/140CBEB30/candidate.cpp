class Allocator_140CBEB30
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

void* sub_0000000140CBE440(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140CBE440

// Allocates a 0xAD0-byte object (4-byte aligned) and constructs it.
// 0x0000000140CBEB30
void* sub_0000000140CBEB30(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_140CBEB30*>(g_0000000141A87F18)->Alloc(0xAD0, 4);
    if (pMemory)
        return sub_0000000140CBE440(pMemory, pArg1, pArg2);
    return nullptr;
}
