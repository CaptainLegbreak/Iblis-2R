// iblis: std:c++17
#include <new>
struct MetaAny_140548580;
typedef void* (*AnyVtable_140548580)(int nOp, const MetaAny_140548580* pAny, void* pOther);

void* sub_00000001408C4E40(int nOp, const MetaAny_140548580* pAny, void* pOther);   // 0x00000001408C4E40
void sub_000000014005F410();   // 0x000000014005F410
struct Object_14088A5F0;
Object_14088A5F0* sub_000000014088A5F0();   // 0x000000014088A5F0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct EngineAllocator_14086B450
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
EngineAllocator_14086B450* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs legacy source spelling; returns the engine allocator


// A string with its 128-byte buffer inside: 0x98 bytes; the capacity's top bit marks the inline buffer.
struct FixedString_14086B450
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x80];                     // 0x18

    explicit FixedString_14086B450(const char* pText);   // 0x00000001404D4970
    // iblis: differs it is the constructor from a C string, which returns the string
    ~FixedString_14086B450()
    {
        if (!bLocal)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// The string's move constructor, which returns the string.
FixedString_14086B450* sub_00000001404D4A20(void* pMemory, FixedString_14086B450* pOther);   // 0x00000001404D4A20
// iblis: differs the verified tree defines it as the move constructor of its string type; called here by address

struct TypeNode_140548580;

// meta_any holding a string by pointer: the basic_any (operation table, storage), its own vtable and the type node.
struct MetaAny_14086B450
{
    AnyVtable_140548580 pfnVtable;          // 0x00
    void* pStorage08;                       // 0x08
    void* pStorage10;                       // 0x10
    void (*pVtable)();                      // 0x18
    TypeNode_140548580* pNode;              // 0x20

    __forceinline explicit MetaAny_14086B450(FixedString_14086B450&& tValue)
        : pStorage08(nullptr)
    {
        FixedString_14086B450* pValue = &tValue;
        pfnVtable = &sub_00000001408C4E40;
        FixedString_14086B450* pNew = nullptr;
        if (void* pMemory = FixedString_14086B450::operator new(sizeof(FixedString_14086B450)))
            pNew = sub_00000001404D4A20(pMemory, pValue);
        pStorage08 = pNew;
        pVtable = &sub_000000014005F410;
        pNode = (TypeNode_140548580*)sub_000000014088A5F0();
    }
};

// non-original: written with the result as an explicit __restrict pointer (the ABI of a by-value return), which
// stands for what LTCG knew: the result does not overlap the allocator global, so the global's load moves above
// the result's first stores as in the image.
// EnTT meta: builds a meta_any holding a string made from the C string the argument points at.
// 0x000000014086B450
MetaAny_14086B450* sub_000000014086B450(MetaAny_14086B450* __restrict pResult, const char* const* ppText)
{
    return new (pResult) MetaAny_14086B450(FixedString_14086B450(*ppText));
}
