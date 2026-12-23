class IAllocator_140D28ED0
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_0000000140D285F0(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140D285F0

// 0x0000000140D28ED0
void* sub_0000000140D28ED0(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_140D28ED0*>((char*)&g_0000000141A87F18)->Alloc(0x6D00, 4);
    if (pMemory)
    {
        return sub_0000000140D285F0(pMemory, pArg1, pArg2);
    }
    return nullptr;
}
