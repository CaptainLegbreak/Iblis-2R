struct sub_00000001406B2A90_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct sub_000000014067E100_Object;
sub_000000014067E100_Object* sub_000000014067E100(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014067E100

// 0x00000001406B2A90
sub_000000014067E100_Object* sub_00000001406B2A90(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406B2A90_Heap*>(g_0000000141A87F18)->Alloc(0x830, 4);
    if (pMemory)
        return sub_000000014067E100(pMemory, pFirst, pSecond);
    return nullptr;
}
