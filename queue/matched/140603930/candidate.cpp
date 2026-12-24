class Allocator_140603930
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Panel_140603A00;
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner);   // 0x0000000140603A00

// Allocates a 0x558-byte object (4-byte aligned) and constructs it.
// 0x0000000140603930
void* sub_0000000140603930(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_140603930*>((char*)&g_0000000141998D18)->Alloc(0x558, 4);
    if (pMemory)
        return ((void*)sub_0000000140603A00((Panel_140603A00*)pMemory, (const char*)pArg1, pArg2));
    return nullptr;
}
