#include <new>

struct String_1401F1CB0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    String_1401F1CB0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
};
struct Group_1401F1CB0
{
    void* a00[5] = {};                      // 0x00
    void* p28 = nullptr;                    // 0x28
};

struct IAllocator_1401F1CB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141721328[];   // 0x0000000141721328
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Base_1401F1CB0
{
    const void* pVtbl;                      // 0x000
    char aBase[0x168 - 0x8];

    Base_1401F1CB0(void* pFirst, void* pSecond) { Object_14066E350(this, pFirst, pSecond); }
};
// The widget's vtable goes in before its members are set.
struct Widget_1401F1CB0 : Base_1401F1CB0
{
    Widget_1401F1CB0(void* pFirst, void* pSecond) : Base_1401F1CB0(pFirst, pSecond) { pVtbl = g_0000000141721328; }
};
struct Object_1401F1CB0 : Widget_1401F1CB0
{
    String_1401F1CB0 sText;                 // 0x168
    Group_1401F1CB0 t190;                   // 0x190
    Group_1401F1CB0 t1C0;                   // 0x1C0
    void* p1F0 = nullptr;                   // 0x1F0
    void* p1F8 = nullptr;                   // 0x1F8
    void* p200 = nullptr;                   // 0x200
    void* p208 = nullptr;                   // 0x208
    void* p210 = nullptr;                   // 0x210
    void* p218 = nullptr;                   // 0x218

    Object_1401F1CB0(void* pFirst, void* pSecond) : Widget_1401F1CB0(pFirst, pSecond) {}
};

// Allocates and constructs a 0x220-byte widget from the shared allocator. Null when the allocation fails.
// 0x00000001401F1CB0
Object_1401F1CB0* sub_00000001401F1CB0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_1401F1CB0*>((char*)&g_0000000141A87F18)->Alloc(0x220, 4);
    return pMemory ? new (pMemory) Object_1401F1CB0(pFirst, pSecond) : nullptr;
}
