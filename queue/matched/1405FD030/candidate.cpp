class Allocator_1405FD030
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* Base_140649500(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001405FD100

// Allocates a 0xA88-byte object (4-byte aligned) and constructs it.
// 0x00000001405FD030
void* sub_00000001405FD030(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_1405FD030*>((char*)&g_0000000141998D18)->Alloc(0xA88, 4);
    if (pMemory)
        return Base_140649500(pMemory, pArg1, pArg2);
    return nullptr;
}
