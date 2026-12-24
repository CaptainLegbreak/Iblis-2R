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
void* sub_000000014068DDE0(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);   // 0x000000014068DDE0
void sub_0000000140063C80();   // 0x0000000140063C80
struct Object_140678070;
Object_140678070* sub_0000000140678070();   // 0x0000000140678070
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

template <class T>
inline void Swap_1404D9D30(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct Vector2_140832480
{
    double fValue;
};

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14087CFE0
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_14087CFE0(MoveTag)
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_14087CFE0()
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_14087CFE0(const Vector2_140832480& tValue)
        : pStorage08(nullptr)
    {
        pfnVtable = &sub_000000014068DDE0;
        _ReadWriteBarrier();
        new (&pStorage08) Vector2_140832480(tValue);
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1404D9D30 : BasicAny_14087CFE0
{
    void (*pVtable)();              // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline MetaAny_1404D9D30()
        : BasicAny_14087CFE0(), pVtable(nullptr), pNode(nullptr)
    {
    }
    __forceinline explicit MetaAny_1404D9D30(const Vector2_140832480& tValue)
        : BasicAny_14087CFE0(tValue), pVtable(&sub_0000000140063C80),
          pNode((TypeNode_1404D9D30*)sub_0000000140678070())
    {
    }
    __forceinline MetaAny_1404D9D30(MetaAny_1404D9D30&& other)
        : BasicAny_14087CFE0(BasicAny_14087CFE0::MoveTag()), pVtable(nullptr), pNode(nullptr)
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
struct MetaHandle_14087CFE0
{
    MetaAny_1404D9D30 tAny;
};

struct Any_140883EC0;
const void* sub_0000000140883EC0(const Any_140883EC0* pAny);   // 0x0000000140883EC0

// The class as this getter sees it: the member at 0x18BC.
#pragma pack(push, 4)
struct Class_14087CFE0
{
    char unk0x00[0x18BC];
    Vector2_140832480 tMember;
};

#pragma pack(pop)

// 0x000000014087CFE0
MetaAny_1404D9D30 sub_000000014087CFE0(MetaHandle_14087CFE0 tInstance)
{
    const Class_14087CFE0* pClass = (const Class_14087CFE0*)sub_0000000140883EC0(reinterpret_cast<const Any_140883EC0*>(&tInstance.tAny));
    return pClass ? MetaAny_1404D9D30(pClass->tMember) : MetaAny_1404D9D30();
}

