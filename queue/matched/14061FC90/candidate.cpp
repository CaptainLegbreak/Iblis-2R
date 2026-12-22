// iblis: std:c++17
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// EnTT meta: meta_func::invoke: calls the function when the number of arguments is right, else returns an empty meta_any.
// The handle is taken by value and destroyed here.
struct StringView_140548580
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140548580
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548580 tName;     // 0x08
};

struct MetaAny_140548580;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140548580
{
    TypeInfo_140548580 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140548580
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
};

typedef void* (*AnyVtable_140548580)(int nOp, const MetaAny_140548580* pAny, void* pOther);

int sub_0000000140087430();   // 0x0000000140087430
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

template <class T>
inline void Swap_140548580(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14061FC90
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_14061FC90(MoveTag)
    {
        pfnVtable = (AnyVtable_140548580)&sub_0000000140087430;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_14061FC90()
    {
        pfnVtable = (AnyVtable_140548580)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140548580 : BasicAny_14061FC90
{
    void (*pVtable)();              // 0x18
    TypeNode_140548580* pNode;      // 0x20

    __forceinline MetaAny_140548580()
        : BasicAny_14061FC90(), pVtable(nullptr), pNode(nullptr)
    {
    }
    __forceinline MetaAny_140548580(MetaAny_140548580&& other)
        : BasicAny_14061FC90(), pVtable(nullptr), pNode(nullptr)
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140548580(pVtable, other.pVtable);
        Swap_140548580(pNode, other.pNode);
    }
    // non-original: the move into the returned object, whose table store the image keeps ahead of the others
    __forceinline MetaAny_140548580(BasicAny_14061FC90::MoveTag, MetaAny_140548580&& other)
        : BasicAny_14061FC90(BasicAny_14061FC90::MoveTag()), pVtable(nullptr), pNode(nullptr)
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140548580(pVtable, other.pVtable);
        Swap_140548580(pNode, other.pNode);
    }
    __forceinline ~MetaAny_140548580()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14061FC90
{
    MetaAny_140548580 tAny;
};

// The meta function node: the number of arguments and the function that converts them and calls.
struct FunctionNode_14061FC90
{
    char unk0x00[0x20];
    unsigned long long nArity;              // 0x20
    char unk0x28[0x18];
    MetaAny_140548580 (*pfnInvoke)(MetaHandle_14061FC90 tInstance, MetaAny_140548580* pArguments);   // 0x40
};

struct MetaFunction_14061FC90
{
    const FunctionNode_14061FC90* pNode;    // 0x00

    MetaAny_140548580 Invoke(MetaHandle_14061FC90 tInstance, MetaAny_140548580* pArguments, unsigned long long nArguments) const;
};

// 0x000000014061FC90
MetaAny_140548580 MetaFunction_14061FC90::Invoke(MetaHandle_14061FC90 tInstance, MetaAny_140548580* pArguments, unsigned long long nArguments) const
{
    return MetaAny_140548580(MetaAny_140548580::MoveTag(), nArguments == pNode->nArity ? pNode->pfnInvoke(static_cast<MetaHandle_14061FC90&&>(tInstance), pArguments) : MetaAny_140548580());
}
