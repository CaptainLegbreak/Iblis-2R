struct sub_00000001406B1F40_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_140657920;
Object_140657920* sub_0000000140657920(Object_140657920* pThis, void* pArg1, void* pArg2);   // 0x0000000140657920

// 0x00000001406B1F40
Object_140657920* sub_00000001406B1F40(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B1F40_Heap*>((char*)&g_0000000141A87F18)->Alloc(0xD0, 4);
    if (pMemory)
        return sub_0000000140657920((Object_140657920*)pMemory, pFirst, pSecond);
    return nullptr;
}
