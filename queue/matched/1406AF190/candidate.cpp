struct sub_00000001406AF190_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_140657A60;
Object_140657A60* sub_0000000140657A60(Object_140657A60* pThis, void* pArg1, void* pArg2);   // 0x0000000140657A60

// 0x00000001406AF190
Object_140657A60* sub_00000001406AF190(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406AF190_Heap*>((char*)&g_0000000141A87F18)->Alloc(0x200, 4);
    if (pMemory)
        return sub_0000000140657A60((Object_140657A60*)pMemory, pFirst, pSecond);
    return nullptr;
}
