struct Heap_140605AA0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void* sub_00000001401597E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401597E0

// Allocates a 0x1a0-byte object from the game heap and constructs it from the two arguments.
// 0x0000000140605AA0
void* sub_0000000140605AA0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_140605AA0*>((char*)&g_0000000141998D18)->Alloc(0x1a0, 4);
    if (pMemory)
        return sub_00000001401597E0(pMemory, pFirst, pSecond);
    return nullptr;
}
