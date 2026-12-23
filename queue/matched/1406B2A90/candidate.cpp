struct sub_00000001406B2A90_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Panel_14067E100;
Panel_14067E100* sub_000000014067E100(Panel_14067E100* pThis, void* szName, void* pOwner);   // 0x000000014067E100

// 0x00000001406B2A90
Panel_14067E100* sub_00000001406B2A90(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B2A90_Heap*>((char*)&g_0000000141A87F18)->Alloc(0x830, 4);
    if (pMemory)
        return sub_000000014067E100((Panel_14067E100*)pMemory, pFirst, pSecond);
    return nullptr;
}
