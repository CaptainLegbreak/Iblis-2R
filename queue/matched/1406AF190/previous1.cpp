struct sub_00000001406AF190_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct sub_0000000140657A60_Object;
sub_0000000140657A60_Object* sub_0000000140657A60(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140657A60

// 0x00000001406AF190
sub_0000000140657A60_Object* sub_00000001406AF190(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406AF190_Heap*>(g_0000000141A87F18)->Alloc(0x200, 4);
    if (pMemory)
        return sub_0000000140657A60(pMemory, pFirst, pSecond);
    return nullptr;
}
