class IAllocator_140CE0700
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_0000000140CDF620(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140CDF620

// 0x0000000140CE0700
void* sub_0000000140CE0700(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_140CE0700*>((char*)&g_0000000141A87F18)->Alloc(0x1CF78, 4);
    if (pMemory)
    {
        return sub_0000000140CDF620(pMemory, pArg1, pArg2);
    }
    return nullptr;
}
