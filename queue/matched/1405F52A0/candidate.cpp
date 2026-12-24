class IAllocator_1405F52A0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_00000001405F4780(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001405F4780

// 0x00000001405F52A0
void* sub_00000001405F52A0(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_1405F52A0*>((char*)&g_0000000141998D18)->Alloc(0x108, 4);
    if (pMemory)
    {
        return sub_00000001405F4780(pMemory, pArg1, pArg2);
    }
    return nullptr;
}
