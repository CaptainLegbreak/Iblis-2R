struct Heap_140675FF0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

void* sub_00000001402256E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001402256E0

// Allocates a 0x230-byte object from the game heap and constructs it from the two arguments.
// 0x0000000140675FF0
void* sub_0000000140675FF0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_140675FF0*>(g_0000000141A87F18)->Alloc(0x230, 4);
    if (pMemory)
        return sub_00000001402256E0(pMemory, pFirst, pSecond);
    return nullptr;
}
