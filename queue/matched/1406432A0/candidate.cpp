struct sub_00000001406432A0_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Panel_14060E770;
Panel_14060E770* sub_000000014060E770(Panel_14060E770* pThis, void* szName, void* pOwner);   // 0x000000014060E770

// 0x00000001406432A0
Panel_14060E770* sub_00000001406432A0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406432A0_Heap*>((char*)&g_0000000141998D18)->Alloc(0x830, 4);
    if (pMemory)
        return sub_000000014060E770((Panel_14060E770*)pMemory, pFirst, pSecond);
    return nullptr;
}
