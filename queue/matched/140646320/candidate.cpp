struct sub_0000000140646320_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct sub_00000001406186D0_Object;
sub_00000001406186D0_Object* Object_1406186D0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406186D0

// 0x0000000140646320
sub_00000001406186D0_Object* sub_0000000140646320(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_0000000140646320_Heap*>((char*)&g_0000000141998D18)->Alloc(0x5C8, 4);
    if (pMemory)
        return Object_1406186D0(pMemory, pFirst, pSecond);
    return nullptr;
}
