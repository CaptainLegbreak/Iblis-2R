class IAllocator_140666E10
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18

void* sub_0000000140666EE0(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140666EE0

// 0x0000000140666E10
void* sub_0000000140666E10(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_140666E10*>(g_0000000141A87F18)->Alloc(0x88, 4);
    if (pMemory)
    {
        return sub_0000000140666EE0(pMemory, pArg1, pArg2);
    }
    return nullptr;
}
