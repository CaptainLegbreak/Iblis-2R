struct sub_0000000140645A70_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct sub_0000000140645B40_Object;
sub_0000000140645B40_Object* sub_0000000140645B40(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140645B40

// 0x0000000140645A70
sub_0000000140645B40_Object* sub_0000000140645A70(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_0000000140645A70_Heap*>((char*)&g_0000000141998D18)->Alloc(0x3D8, 4);
    if (pMemory)
        return sub_0000000140645B40(pMemory, pFirst, pSecond);
    return nullptr;
}
