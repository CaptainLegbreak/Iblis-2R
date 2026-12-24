struct sub_0000000140642780_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_1405E7FE0;
Object_1405E7FE0* sub_00000001405E7FE0(Object_1405E7FE0* pThis, void* pArg1, void* pArg2);   // 0x00000001405E7FE0

// 0x0000000140642780
Object_1405E7FE0* sub_0000000140642780(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_0000000140642780_Heap*>((char*)&g_0000000141998D18)->Alloc(0xD0, 4);
    if (pMemory)
        return sub_00000001405E7FE0((Object_1405E7FE0*)pMemory, pFirst, pSecond);
    return nullptr;
}
