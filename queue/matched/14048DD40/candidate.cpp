class IAllocator_14048DD40
{
public:
    virtual void vfunc0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_000000014048D5E0(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014048D5E0

// 0x000000014048DD40
void* sub_000000014048DD40(void* pContext, void* pArg1, void* pArg2)
{
    // the allocator is declared opaque so the virtual call is not devirtualized
    void* pMemory = reinterpret_cast<IAllocator_14048DD40*>((char*)&g_0000000141998D18)->Alloc(0x1718, 4);
    if (pMemory)
    {
        return sub_000000014048D5E0(pMemory, pArg1, pArg2);
    }
    return nullptr;
}
