struct Heap_14060C420
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_14060C2F0;
Object_14060C2F0* sub_000000014060C2F0(Object_14060C2F0* pThis, void* pArg1, void* pArg2);   // 0x000000014060C2F0

// Allocates a 0x158-byte object from the game heap and constructs it from the two arguments.
// 0x000000014060C420
void* sub_000000014060C420(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_14060C420*>((char*)&g_0000000141998D18)->Alloc(0x158, 4);
    if (pMemory)
        return ((void*)sub_000000014060C2F0((Object_14060C2F0*)pMemory, pFirst, pSecond));
    return nullptr;
}
