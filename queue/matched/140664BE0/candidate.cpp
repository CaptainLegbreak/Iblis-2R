class IAllocator_140664BE0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_00000001406640C0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001406640C0

// 0x0000000140664BE0
void* sub_0000000140664BE0(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_140664BE0*>((char*)&g_0000000141A87F18)->Alloc(0x108, 4);
    if (pMemory)
    {
        return sub_00000001406640C0(pMemory, pArg1, pArg2);
    }
    return nullptr;
}
