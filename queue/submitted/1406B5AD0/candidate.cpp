struct sub_00000001406B5AD0_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct sub_00000001406880C0_Object;
sub_00000001406880C0_Object* sub_00000001406880C0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406880C0

// 0x00000001406B5AD0
sub_00000001406880C0_Object* sub_00000001406B5AD0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B5AD0_Heap*>(g_0000000141A87F18)->Alloc(0x5C8, 4);
    if (pMemory)
        return sub_00000001406880C0(pMemory, pFirst, pSecond);
    return nullptr;
}
