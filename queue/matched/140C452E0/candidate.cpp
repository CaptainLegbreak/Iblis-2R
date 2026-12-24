#include <new>

struct Object_140C448F0
{
    __declspec(align(8)) char aData[0x190];

    Object_140C448F0();   // 0x0000000140C448F0
};

struct IAllocator_140C452E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416A8728[];   // 0x00000001416A8728
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

struct Base_140C452E0
{
    const void* pVtbl;                      // 0x000
    char aBase[0x168 - 0x8];

    Base_140C452E0(void* pFirst, void* pSecond) { Object_1405FEA10(this, pFirst, pSecond); }
};
// The widget's vtable goes in before its members are set.
struct Widget_140C452E0 : Base_140C452E0
{
    Widget_140C452E0(void* pFirst, void* pSecond) : Base_140C452E0(pFirst, pSecond) { pVtbl = g_00000001416A8728; }
};
struct Object_140C452E0 : Widget_140C452E0
{
    Object_140C448F0 a168[7];               // 0x168
    int nC58 = 0;                           // 0xC58
    bool bC5C = false;                      // 0xC5C
    int nC60 = 0;                           // 0xC60
    bool bC64 = false;                      // 0xC64
    void* pC68 = nullptr;                   // 0xC68
    void* pC70 = nullptr;                   // 0xC70
    void* pC78 = nullptr;                   // 0xC78
    int nC80 = 0x7FFFFFFF;                  // 0xC80
    void* pC88 = nullptr;                   // 0xC88
    void* pC90 = nullptr;                   // 0xC90
    void* pC98 = nullptr;                   // 0xC98
    void* pCA0 = nullptr;                   // 0xCA0
    void* pCA8 = nullptr;                   // 0xCA8
    void* pCB0 = nullptr;                   // 0xCB0
    void* pCB8 = nullptr;                   // 0xCB8
    bool bCC0 = false;                      // 0xCC0
    bool bCC1 = false;                      // 0xCC1

    Object_140C452E0(void* pFirst, void* pSecond) : Widget_140C452E0(pFirst, pSecond) {}
};

// Allocates and constructs a 0xCC8-byte widget with seven named entries from the shared allocator. Null when the allocation fails.
// 0x0000000140C452E0
Object_140C452E0* sub_0000000140C452E0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<IAllocator_140C452E0*>((char*)&g_0000000141998D18)->Alloc(0xCC8, 4);
    return pMemory ? new (pMemory) Object_140C452E0(pFirst, pSecond) : nullptr;
}
