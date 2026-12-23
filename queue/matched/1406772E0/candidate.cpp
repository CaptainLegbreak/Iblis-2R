struct Heap_1406772E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Widget_1406773B0;
Widget_1406773B0* sub_00000001406773B0(Widget_1406773B0* self, void* a, void* b);   // 0x00000001406773B0

// Allocates a 0x7b8-byte object from the game heap and constructs it from the two arguments.
// 0x00000001406772E0
void* sub_00000001406772E0(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_1406772E0*>((char*)&g_0000000141A87F18)->Alloc(0x7b8, 4);
    if (pMemory)
        return ((void*)sub_00000001406773B0((Widget_1406773B0*)pMemory, pFirst, pSecond));
    return nullptr;
}
