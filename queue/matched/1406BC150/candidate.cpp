struct sub_00000001406BC150_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct sub_00000001406BBBC0_Object;
sub_00000001406BBBC0_Object* sub_00000001406BBBC0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406BBBC0

// 0x00000001406BC150
sub_00000001406BBBC0_Object* sub_00000001406BC150(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406BC150_Heap*>((char*)&g_0000000141A87F18)->Alloc(0x2C8, 4);
    if (pMemory)
        return sub_00000001406BBBC0(pMemory, pFirst, pSecond);
    return nullptr;
}
