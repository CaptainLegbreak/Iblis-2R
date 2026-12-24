struct Heap_140606730
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* Control_14064A530(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401E1A40

// Allocates a 0x230-byte object from the game heap and constructs it from the two arguments.
// 0x0000000140606730
void* sub_0000000140606730(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_140606730*>((char*)&g_0000000141998D18)->Alloc(0x230, 4);
    if (pMemory)
        return Control_14064A530(pMemory, pFirst, pSecond);
    return nullptr;
}
