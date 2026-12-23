struct Heap_1406899E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_00000001406891E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406891E0

// Allocates a 0x978-byte object from the game heap and constructs it from the two arguments.
// 0x00000001406899E0
void* sub_00000001406899E0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_1406899E0*>((char*)&g_0000000141A87F18)->Alloc(0x978, 4);
    if (pMemory)
        return sub_00000001406891E0(pMemory, pFirst, pSecond);
    return nullptr;
}
