// iblis: std:c++17
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// EnTT meta: meta_getter<Type, &Type::member> for one data member: a meta_any holding a copy of the member, or an
// empty one when the instance is not a Type. The handle is taken by value and destroyed here.
struct StringView_1404D9D30
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1404D9D30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1404D9D30 tName;     // 0x08
};

struct MetaAny_1404D9D30;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1404D9D30
{
    TypeInfo_1404D9D30 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1404D9D30
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};

typedef void* (*AnyVtable_1404D9D30)(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);

int sub_0000000140078600();   // 0x0000000140078600
void* sub_00000001405587B0(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);   // 0x00000001405587B0
void sub_0000000140063C80();   // 0x0000000140063C80
struct Object_14050ABB0;
Object_14050ABB0* sub_000000014050ABB0();   // 0x000000014050ABB0
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

template <class T>
inline void Swap_1404D9D30(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}


// A string with its buffer inside: 0xB8 bytes. The copy constructor is out of line.
struct FixedString_1408234A0
{
    char aData[0xB8];

    FixedString_1408234A0(const FixedString_1408234A0& other);   // 0x00000001400F2880
    // iblis: differs it is the copy constructor, which returns the string
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1408234A0
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_1408234A0(MoveTag)
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_1408234A0()
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1408234A0(const FixedString_1408234A0& tValue)
        : pStorage08(nullptr)
    {
        const FixedString_1408234A0* pValue = &tValue;
        pfnVtable = &sub_00000001405587B0;
        FixedString_1408234A0* pNew = new FixedString_1408234A0(*pValue);
        pStorage08 = pNew;
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1404D9D30 : BasicAny_1408234A0
{
    void (*pVtable)();              // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline MetaAny_1404D9D30()
        : BasicAny_1408234A0(), pVtable(nullptr), pNode(nullptr)
    {
    }
    __forceinline explicit MetaAny_1404D9D30(const FixedString_1408234A0& tValue)
        : BasicAny_1408234A0(tValue), pVtable(&sub_0000000140063C80),
          pNode((TypeNode_1404D9D30*)sub_000000014050ABB0())
    {
    }
    __forceinline MetaAny_1404D9D30(MetaAny_1404D9D30&& other)
        : BasicAny_1408234A0(BasicAny_1408234A0::MoveTag()), pVtable(nullptr), pNode(nullptr)
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_1404D9D30(pVtable, other.pVtable);
        Swap_1404D9D30(pNode, other.pNode);
    }
    __forceinline ~MetaAny_1404D9D30()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1408234A0
{
    MetaAny_1404D9D30 tAny;
};

struct Any_140848450;
const void* sub_0000000140848450(const Any_140848450* pAny);   // 0x0000000140848450

// The class as this getter sees it: the member at 0x170.
struct Class_1408234A0
{
    char unk0x00[0x170];
    FixedString_1408234A0 tMember;
};

// 0x00000001408234A0
MetaAny_1404D9D30 sub_00000001408234A0(MetaHandle_1408234A0 tInstance)
{
    const Class_1408234A0* pClass = (const Class_1408234A0*)sub_0000000140848450(reinterpret_cast<const Any_140848450*>(&tInstance.tAny));
    return pClass ? MetaAny_1404D9D30(pClass->tMember) : MetaAny_1404D9D30();
}

