struct sub_000000014064C9A0_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct sub_000000014064C410_Object;
sub_000000014064C410_Object* sub_000000014064C410(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014064C410

// 0x000000014064C9A0
sub_000000014064C410_Object* sub_000000014064C9A0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_000000014064C9A0_Heap*>((char*)&g_0000000141998D18)->Alloc(0x2C8, 4);
    if (pMemory)
        return sub_000000014064C410(pMemory, pFirst, pSecond);
    return nullptr;
}
