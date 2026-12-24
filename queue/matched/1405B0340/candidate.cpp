// iblis: std:c++17
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// EnTT meta: meta_func::invoke: calls the function when the number of arguments is right, else returns an empty meta_any.
// The handle is taken by value and destroyed here.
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
struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

template <class T>
inline void Swap_1404D9D30(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1405B0340
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_1405B0340(MoveTag)
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_1405B0340()
    {
        pfnVtable = (AnyVtable_1404D9D30)&sub_0000000140078600;
        pStorage08 = nullptr;
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1404D9D30 : BasicAny_1405B0340
{
    void (*pVtable)();              // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline MetaAny_1404D9D30()
        : BasicAny_1405B0340(), pVtable(nullptr), pNode(nullptr)
    {
    }
    __forceinline MetaAny_1404D9D30(MetaAny_1404D9D30&& other)
        : BasicAny_1405B0340(), pVtable(nullptr), pNode(nullptr)
    {
        sub_0000000140170700((Callable_140170700*)this, (Callable_140170700*)&other);
        Swap_1404D9D30(pVtable, other.pVtable);
        Swap_1404D9D30(pNode, other.pNode);
    }
    // non-original: the move into the returned object, whose table store the image keeps ahead of the others
    __forceinline MetaAny_1404D9D30(BasicAny_1405B0340::MoveTag, MetaAny_1404D9D30&& other)
        : BasicAny_1405B0340(BasicAny_1405B0340::MoveTag()), pVtable(nullptr), pNode(nullptr)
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
struct MetaHandle_1405B0340
{
    MetaAny_1404D9D30 tAny;
};

// The meta function node: the number of arguments and the function that converts them and calls.
struct FunctionNode_1405B0340
{
    char unk0x00[0x20];
    unsigned long long nArity;              // 0x20
    char unk0x28[0x18];
    MetaAny_1404D9D30 (*pfnInvoke)(MetaHandle_1405B0340 tInstance, MetaAny_1404D9D30* pArguments);   // 0x40
};

struct MetaFunction_1405B0340
{
    const FunctionNode_1405B0340* pNode;    // 0x00

    MetaAny_1404D9D30 Invoke(MetaHandle_1405B0340 tInstance, MetaAny_1404D9D30* pArguments, unsigned long long nArguments) const;
};

// 0x00000001405B0340
MetaAny_1404D9D30 MetaFunction_1405B0340::Invoke(MetaHandle_1405B0340 tInstance, MetaAny_1404D9D30* pArguments, unsigned long long nArguments) const
{
    return MetaAny_1404D9D30(MetaAny_1404D9D30::MoveTag(), nArguments == pNode->nArity ? pNode->pfnInvoke(static_cast<MetaHandle_1405B0340&&>(tInstance), pArguments) : MetaAny_1404D9D30());
}
