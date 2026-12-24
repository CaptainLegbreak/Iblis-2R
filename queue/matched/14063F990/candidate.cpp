struct sub_000000014063F990_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_1405E8120;
Object_1405E8120* sub_00000001405E8120(Object_1405E8120* pThis, void* pArg1, void* pArg2);   // 0x00000001405E8120

// 0x000000014063F990
Object_1405E8120* sub_000000014063F990(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_000000014063F990_Heap*>((char*)&g_0000000141998D18)->Alloc(0x200, 4);
    if (pMemory)
        return sub_00000001405E8120((Object_1405E8120*)pMemory, pFirst, pSecond);
    return nullptr;
}
