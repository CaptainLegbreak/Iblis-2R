struct Heap_140681FD0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_0000000140680400(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140680400

// Allocates a 0x12c8-byte object from the game heap and constructs it from the two arguments.
// 0x0000000140681FD0
void* sub_0000000140681FD0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_140681FD0*>((char*)&g_0000000141A87F18)->Alloc(0x12c8, 4);
    if (pMemory)
        return sub_0000000140680400(pMemory, pFirst, pSecond);
    return nullptr;
}
