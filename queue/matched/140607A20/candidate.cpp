struct Heap_140607A20
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Widget_140607AF0;
Widget_140607AF0* sub_0000000140607AF0(Widget_140607AF0* self, void* a, void* b);   // 0x0000000140607AF0

// Allocates a 0x7b8-byte object from the game heap and constructs it from the two arguments.
// 0x0000000140607A20
void* sub_0000000140607A20(void* pFactory, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Heap_140607A20*>((char*)&g_0000000141998D18)->Alloc(0x7b8, 4);
    if (pMemory)
        return ((void*)sub_0000000140607AF0((Widget_140607AF0*)pMemory, pFirst, pSecond));
    return nullptr;
}
