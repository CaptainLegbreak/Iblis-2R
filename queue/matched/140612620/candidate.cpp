struct Heap_140612620
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_0000000140610A60(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140610A60

// Allocates a 0x12c8-byte object from the game heap and constructs it from the two arguments.
// 0x0000000140612620
void* sub_0000000140612620(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_140612620*>((char*)&g_0000000141998D18)->Alloc(0x12c8, 4);
    if (pMemory)
        return sub_0000000140610A60(pMemory, pFirst, pSecond);
    return nullptr;
}
