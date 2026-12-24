class IAllocator_140494320
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_00000001404936B0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001404936B0

// 0x0000000140494320
void* sub_0000000140494320(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_140494320*>((char*)&g_0000000141998D18)->Alloc(0xEA0, 4);
    if (pMemory)
    {
        return sub_00000001404936B0(pMemory, pArg1, pArg2);
    }
    return nullptr;
}
