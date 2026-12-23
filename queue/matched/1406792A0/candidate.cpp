#include <chrono>
class Heap_1406792A0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* const g_000000014173F520[];   // 0x000000014173F520

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350


struct Base_1406792A0
{
    void* const* pVtbl;                     // 0x000
    char aUnknown008[0x168 - 0x008];

    Base_1406792A0(void* pFirst, void* pSecond) { Object_14066E350(this, pFirst, pSecond); }
};
struct Typed_1406792A0 : Base_1406792A0
{
    Typed_1406792A0(void* pFirst, void* pSecond) : Base_1406792A0(pFirst, pSecond) { pVtbl = g_000000014173F520; }
};
struct Values_1406792A0
{
    void* pValues;                          // 0x000
    unsigned long long nValues;             // 0x008
    unsigned long long nCapacity;           // 0x010, top bit: the inline values are used
    char aInline[0xA38 - 0x180];            // 0x018

    Values_1406792A0() : nValues(0), nCapacity(0x8000000000000003) { pValues = aInline; }
};
struct Widget_1406792A0 : Typed_1406792A0
{
    Values_1406792A0 tValues;               // 0x168
    bool bA38 = true;                       // 0xA38
    bool bA39 = false;                      // 0xA39
    int nA3C = 20;                          // 0xA3C
    int nA40 = 5;                           // 0xA40
    int nInterval = 1000;                   // 0xA44
    std::chrono::nanoseconds nNanoseconds{};// 0xA48
    int nA50 = 22;                          // 0xA50
    int nA54;                               // 0xA54

    Widget_1406792A0(void* pFirst, void* pSecond) : Typed_1406792A0(pFirst, pSecond) {}
};

// Makes the widget: memory from the heap, the base constructor, then its own table and fields.
// 0x00000001406792A0
void* sub_00000001406792A0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_1406792A0*)((char*)&g_0000000141A87F18))->Alloc(sizeof(Widget_1406792A0), 4);
    if (pMemory)
        return new (pMemory) Widget_1406792A0(pFirst, pSecond);
    return nullptr;
}
