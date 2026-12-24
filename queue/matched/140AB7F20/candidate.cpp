struct Hooks_140AC6E00;
Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0

struct IAllocator_140AB6310;
struct Element_140AB6310
{
    char unk0x00[0x10];
};

// A growable array of 16-byte elements through the allocator adapter.
struct Array_140AB6310
{
    IAllocator_140AB6310* pAllocator;       // 0x00
    Element_140AB6310* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

// A growable array of pointers through the allocator adapter.
struct PointerArray_140AC14F0
{
    void* pOwner;                   // 0x00
    const void** pData;             // 0x08
    unsigned int nCount;            // 0x10
    unsigned int nCapacity;         // 0x14
};

void sub_0000000140AB6310(Array_140AB6310* pArray, unsigned int nMinCapacity);   // 0x0000000140AB6310
struct SocketArray_140ACA350;
// Grows the pointer array's storage to at least the count (the same record type 140AA1410 builds).
void sub_0000000140AA1BC0(SocketArray_140ACA350* pArray, unsigned int nMinCapacity);   // 0x0000000140AA1BC0

struct Range_140AB7F20
{
    void* pFirst;
    void* pLast;
};

struct Vector_140AB7F20
{
    Vector_140AB7F20() : tUsed(), pEnd(nullptr) {}
    Range_140AB7F20 tUsed;
    void* pEnd;
};

// The array wrappers: each takes the shared adapter and reserves nothing.
struct Items_140AB7F20 : Array_140AB6310
{
    Items_140AB7F20()
    {
        pAllocator = reinterpret_cast<IAllocator_140AB6310*>(sub_0000000140AB60C0());
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_0000000140AB6310(this, 0);
    }
};

struct Pointers_140AB7F20 : PointerArray_140AC14F0
{
    Pointers_140AB7F20()
    {
        pOwner = sub_0000000140AB60C0();
        pData = nullptr;
        nCount = 0;
        nCapacity = 0;
        sub_0000000140AA1BC0(reinterpret_cast<SocketArray_140ACA350*>(static_cast<PointerArray_140AC14F0*>(this)), 0);
    }
};

struct Tables_140AB7F20
{
    Items_140AB7F20 tFirst;                 // 0x00
    Pointers_140AB7F20 tSecond;             // 0x18
    Items_140AB7F20 tThird;                 // 0x30
    Pointers_140AB7F20 tFourth;             // 0x48
    Vector_140AB7F20 tList60;               // 0x60
    Vector_140AB7F20 tList78;               // 0x78
    Vector_140AB7F20 tList90;               // 0x90
    Vector_140AB7F20 tListA8;               // 0xA8

    Tables_140AB7F20();
};

// 0x0000000140AB7F20
Tables_140AB7F20::Tables_140AB7F20()
{
}
