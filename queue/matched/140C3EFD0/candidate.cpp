#include <chrono>
class Heap_140C3EFD0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* const g_00000001416A7E80[];   // 0x00000001416A7E80

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10


struct Base_140C3EFD0
{
    void* const* pVtbl;                     // 0x000
    char aUnknown008[0x168 - 0x008];

    Base_140C3EFD0(void* pFirst, void* pSecond) { Object_1405FEA10(this, pFirst, pSecond); }
};
struct Typed_140C3EFD0 : Base_140C3EFD0
{
    Typed_140C3EFD0(void* pFirst, void* pSecond) : Base_140C3EFD0(pFirst, pSecond) { pVtbl = g_00000001416A7E80; }
};
struct InlineString16
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18
};
struct StringSets_140C3E810
{
    InlineString16 aFirst[16];              // 0x000
    int nFirst;                             // 0x280
    InlineString16 aSecond[16];             // 0x288
    int nSecond;                            // 0x508

    StringSets_140C3E810();                 // 0x0000000140C3E810
};
struct Widget_140C3EFD0 : Typed_140C3EFD0
{
    StringSets_140C3E810 aSets[4];          // 0x0168
    float f15A8 = 1.0f;                     // 0x15A8
    float f15AC = 1.0f;                     // 0x15AC
    float f15B0 = 0.0f;                     // 0x15B0
    float f15B4 = 0.5f;                     // 0x15B4
    float f15B8 = 0.375f;                   // 0x15B8
    float f15BC = 0.25f;                    // 0x15BC
    float f15C0 = 0.125f;                   // 0x15C0
    int a15C4[4] = {};                      // 0x15C4
    int n15D4 = 6;                          // 0x15D4
    int n15D8 = 10;                         // 0x15D8
    int n15DC = 0;                          // 0x15DC
    bool b15E0 = false;                     // 0x15E0

    Widget_140C3EFD0(void* pFirst, void* pSecond) : Typed_140C3EFD0(pFirst, pSecond) {}
};

// Makes the widget: memory from the heap, the base constructor, then its own table, four string sets and fields.
// 0x0000000140C3EFD0
void* sub_0000000140C3EFD0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140C3EFD0*)((char*)&g_0000000141998D18))->Alloc(sizeof(Widget_140C3EFD0), 4);
    if (pMemory)
        return new (pMemory) Widget_140C3EFD0(pFirst, pSecond);
    return nullptr;
}
