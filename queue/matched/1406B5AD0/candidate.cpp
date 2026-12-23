struct sub_00000001406B5AD0_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct sub_00000001406880C0_Object;
sub_00000001406880C0_Object* Object_1406880C0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406880C0

// 0x00000001406B5AD0
sub_00000001406880C0_Object* sub_00000001406B5AD0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B5AD0_Heap*>((char*)&g_0000000141A87F18)->Alloc(0x5C8, 4);
    if (pMemory)
        return Object_1406880C0(pMemory, pFirst, pSecond);
    return nullptr;
}
