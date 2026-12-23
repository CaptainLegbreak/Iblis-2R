struct Heap_1406929F0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_00000001406927D0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406927D0

// Allocates a 0x208-byte object from the game heap and constructs it from the two arguments.
// 0x00000001406929F0
void* sub_00000001406929F0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_1406929F0*>((char*)&g_0000000141A87F18)->Alloc(0x208, 4);
    if (pMemory)
        return sub_00000001406927D0(pMemory, pFirst, pSecond);
    return nullptr;
}
