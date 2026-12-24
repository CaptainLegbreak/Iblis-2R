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
void* sub_00000001408850E0(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);   // 0x00000001408850E0
void sub_0000000140063C80();   // 0x0000000140063C80
struct Object_1408759D0;
Object_1408759D0* sub_00000001408759D0();   // 0x00000001408759D0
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
struct BasicAny_1408820B0
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_1408820B0(MoveTag)
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_1408820B0()
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1408820B0(const Value16_14067BAC0& tValue)
        : pStorage08(nullptr)
    {
        pfnVtable = &sub_00000001408850E0;
        _ReadWriteBarrier();
        new (&pStorage08) Value16_14067BAC0(tValue);
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1404D9D30 : BasicAny_1408820B0
{
    void (*pVtable)();              // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline MetaAny_1404D9D30()
        : BasicAny_1408820B0(), pVtable(nullptr), pNode(nullptr)
    {
    }
    __forceinline explicit MetaAny_1404D9D30(const Value16_14067BAC0& tValue)
        : BasicAny_1408820B0(tValue), pVtable(&sub_0000000140063C80),
          pNode((TypeNode_1404D9D30*)sub_00000001408759D0())
    {
    }
    __forceinline MetaAny_1404D9D30(MetaAny_1404D9D30&& other)
        : BasicAny_1408820B0(BasicAny_1408820B0::MoveTag()), pVtable(nullptr), pNode(nullptr)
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
struct MetaHandle_1408820B0
{
    MetaAny_1404D9D30 tAny;
};

struct Any_140884600;
const void* sub_0000000140884600(const Any_140884600* pAny);   // 0x0000000140884600

// The class as this getter sees it: the member at 0x10.
#pragma pack(push, 4)
struct Class_1408820B0
{
    char unk0x00[0x10];
    Value16_14067BAC0 tMember;
};

#pragma pack(pop)

// 0x00000001408820B0
MetaAny_1404D9D30 sub_00000001408820B0(MetaHandle_1408820B0 tInstance)
{
    const Class_1408820B0* pClass = (const Class_1408820B0*)sub_0000000140884600(reinterpret_cast<const Any_140884600*>(&tInstance.tAny));
    return pClass ? MetaAny_1404D9D30(pClass->tMember) : MetaAny_1404D9D30();
}

