struct sub_00000001406B5260_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct sub_00000001406B5330_Object;
sub_00000001406B5330_Object* sub_00000001406B5330(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406B5330

// 0x00000001406B5260
sub_00000001406B5330_Object* sub_00000001406B5260(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B5260_Heap*>(g_0000000141A87F18)->Alloc(0x3D8, 4);
    if (pMemory)
        return sub_00000001406B5330(pMemory, pFirst, pSecond);
    return nullptr;
}
