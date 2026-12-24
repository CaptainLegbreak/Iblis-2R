#include <chrono>
class Heap_140609920
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* const g_0000000141652898[];   // 0x0000000141652898

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10


struct Base_140609920
{
    void* const* pVtbl;                     // 0x000
    char aUnknown008[0x168 - 0x008];

    Base_140609920(void* pFirst, void* pSecond) { Object_1405FEA10(this, pFirst, pSecond); }
};
struct Typed_140609920 : Base_140609920
{
    Typed_140609920(void* pFirst, void* pSecond) : Base_140609920(pFirst, pSecond) { pVtbl = g_0000000141652898; }
};
struct Values_140609920
{
    void* pValues;                          // 0x000
    unsigned long long nValues;             // 0x008
    unsigned long long nCapacity;           // 0x010, top bit: the inline values are used
    char aInline[0xA38 - 0x180];            // 0x018

    Values_140609920() : nValues(0), nCapacity(0x8000000000000003) { pValues = aInline; }
};
struct Widget_140609920 : Typed_140609920
{
    Values_140609920 tValues;               // 0x168
    bool bA38 = true;                       // 0xA38
    bool bA39 = false;                      // 0xA39
    int nA3C = 20;                          // 0xA3C
    int nA40 = 5;                           // 0xA40
    int nInterval = 1000;                   // 0xA44
    std::chrono::nanoseconds nNanoseconds{};// 0xA48
    int nA50 = 22;                          // 0xA50
    int nA54;                               // 0xA54

    Widget_140609920(void* pFirst, void* pSecond) : Typed_140609920(pFirst, pSecond) {}
};

// Makes the widget: memory from the heap, the base constructor, then its own table and fields.
// 0x0000000140609920
void* sub_0000000140609920(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140609920*)((char*)&g_0000000141998D18))->Alloc(sizeof(Widget_140609920), 4);
    if (pMemory)
        return new (pMemory) Widget_140609920(pFirst, pSecond);
    return nullptr;
}
