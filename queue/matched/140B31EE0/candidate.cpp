struct Hooks_140B40DC0;
Hooks_140B40DC0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0

struct IAllocator_140B302D0;
struct Element_140B302D0
{
    char unk0x00[0x10];
};

// A growable array of 16-byte elements through the allocator adapter.
struct Array_140B302D0
{
    IAllocator_140B302D0* pAllocator;       // 0x00
    Element_140B302D0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

// A growable array of pointers through the allocator adapter.
struct PointerArray_140B3B4B0
{
    void* pOwner;                   // 0x00
    const void** pData;             // 0x08
    unsigned int nCount;            // 0x10
    unsigned int nCapacity;         // 0x14
};

void sub_0000000140B302D0(Array_140B302D0* pArray, unsigned int nMinCapacity);   // 0x0000000140B302D0
struct SocketArray_140B44310;
// Grows the pointer array's storage to at least the count (the same record type 140B1B2E0 builds).
void sub_0000000140B1BA90(SocketArray_140B44310* pArray, unsigned int nMinCapacity);   // 0x0000000140B1BA90

struct Range_140B31EE0
{
    void* pFirst;
    void* pLast;
};

struct Vector_140B31EE0
{
    Vector_140B31EE0() : tUsed(), pEnd(nullptr) {}
    Range_140B31EE0 tUsed;
    void* pEnd;
};

// The array wrappers: each takes the shared adapter and reserves nothing.
struct Items_140B31EE0 : Array_140B302D0
{
    Items_140B31EE0()
    {
        pAllocator = reinterpret_cast<IAllocator_140B302D0*>(sub_0000000140B2F0D0());
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        sub_0000000140B302D0(this, 0);
    }
};

struct Pointers_140B31EE0 : PointerArray_140B3B4B0
{
    Pointers_140B31EE0()
    {
        pOwner = sub_0000000140B2F0D0();
        pData = nullptr;
        nCount = 0;
        nCapacity = 0;
        sub_0000000140B1BA90(reinterpret_cast<SocketArray_140B44310*>(static_cast<PointerArray_140B3B4B0*>(this)), 0);
    }
};

struct Tables_140B31EE0
{
    Items_140B31EE0 tFirst;                 // 0x00
    Pointers_140B31EE0 tSecond;             // 0x18
    Items_140B31EE0 tThird;                 // 0x30
    Pointers_140B31EE0 tFourth;             // 0x48
    Vector_140B31EE0 tList60;               // 0x60
    Vector_140B31EE0 tList78;               // 0x78
    Vector_140B31EE0 tList90;               // 0x90
    Vector_140B31EE0 tListA8;               // 0xA8

    Tables_140B31EE0();
};

// 0x0000000140B31EE0
Tables_140B31EE0::Tables_140B31EE0()
{
}
