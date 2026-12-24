class Allocator_1406003A0
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_0000000140601010(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140601010

// Allocates a 0x680-byte object (4-byte aligned) and constructs it.
// 0x00000001406003A0
void* sub_00000001406003A0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<Allocator_1406003A0*>((char*)&g_0000000141998D18)->Alloc(0x680, 4);
    if (pMemory)
        return sub_0000000140601010(pMemory, pArg1, pArg2);
    return nullptr;
}
