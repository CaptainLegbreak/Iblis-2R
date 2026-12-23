struct Heap_14067BDC0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Object_14067BC90;
Object_14067BC90* sub_000000014067BC90(Object_14067BC90* pThis, void* pArg1, void* pArg2);   // 0x000000014067BC90

// Allocates a 0x158-byte object from the game heap and constructs it from the two arguments.
// 0x000000014067BDC0
void* sub_000000014067BDC0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_14067BDC0*>((char*)&g_0000000141A87F18)->Alloc(0x158, 4);
    if (pMemory)
        return ((void*)sub_000000014067BC90((Object_14067BC90*)pMemory, pFirst, pSecond));
    return nullptr;
}
