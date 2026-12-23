class IAllocator_1404E0B00
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_00000001404DFE90(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001404DFE90

// 0x00000001404E0B00
void* sub_00000001404E0B00(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_1404E0B00*>((char*)&g_0000000141A87F18)->Alloc(0xEA0, 4);
    if (pMemory)
    {
        return sub_00000001404DFE90(pMemory, pArg1, pArg2);
    }
    return nullptr;
}
