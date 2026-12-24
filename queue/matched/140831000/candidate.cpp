// Ported by tools/clone_port.py from the verified 0x000000014067BAC0 (sub_000000014067BAC0): the same code once relocations are masked.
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
void* sub_000000014068D030(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);   // 0x000000014068D030
void sub_0000000140063C80();   // 0x0000000140063C80
struct Object_140677E50;
Object_140677E50* sub_0000000140677E50();   // 0x0000000140677E50
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

template <class T>
inline void Swap_1404D9D30(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct Value16_14067BAC0
{
    unsigned long long aValue[2];
};

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14067BAC0
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_14067BAC0(MoveTag)
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_14067BAC0()
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14067BAC0(const Value16_14067BAC0& tValue)
        : pStorage08(nullptr)
    {
        pfnVtable = &sub_000000014068D030;
        _ReadWriteBarrier();
        new (&pStorage08) Value16_14067BAC0(tValue);
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1404D9D30 : BasicAny_14067BAC0
{
    void (*pVtable)();              // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline MetaAny_1404D9D30()
        : BasicAny_14067BAC0(), pVtable(nullptr), pNode(nullptr)
    {
    }
    __forceinline explicit MetaAny_1404D9D30(const Value16_14067BAC0& tValue)
        : BasicAny_14067BAC0(tValue), pVtable(&sub_0000000140063C80),
          pNode((TypeNode_1404D9D30*)sub_0000000140677E50())
    {
    }
    __forceinline MetaAny_1404D9D30(MetaAny_1404D9D30&& other)
        : BasicAny_14067BAC0(BasicAny_14067BAC0::MoveTag()), pVtable(nullptr), pNode(nullptr)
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
struct MetaHandle_14067BAC0
{
    MetaAny_1404D9D30 tAny;
};

struct Any_14084A6F0;
const void* sub_000000014084A6F0(const Any_14084A6F0* pAny);   // 0x000000014084A6F0

// The class as this getter sees it: the member at 0x18.
#pragma pack(push, 4)
struct Class_14067BAC0
{
    char unk0x00[0x18];
    Value16_14067BAC0 tMember;
};

#pragma pack(pop)

// 0x0000000140831000
MetaAny_1404D9D30 sub_0000000140831000(MetaHandle_14067BAC0 tInstance)
{
    const Class_14067BAC0* pClass = (const Class_14067BAC0*)sub_000000014084A6F0(reinterpret_cast<const Any_14084A6F0*>(&tInstance.tAny));
    return pClass ? MetaAny_1404D9D30(pClass->tMember) : MetaAny_1404D9D30();
}

