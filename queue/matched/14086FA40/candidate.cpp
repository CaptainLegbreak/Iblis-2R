// iblis: std:c++17
// EnTT meta: meta_func_node::invoke for one member function: hands the instance (moved) and the argument array on to
// the function that unpacks them.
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
struct BasicAny_140551500
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    __forceinline BasicAny_140551500()
        : pStorage08(nullptr)
    {
        pfnVtable = (AnyVtable_140548580)&sub_0000000140087430;
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140548580 : BasicAny_140551500
{
    void (*pVtable)();              // 0x18
    TypeNode_140548580* pNode;      // 0x20

    __forceinline MetaAny_140548580(MetaAny_140548580&& other)
        : pVtable(nullptr), pNode(nullptr)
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

MetaAny_140548580 sub_00000001408AD860(MetaAny_140548580 tInstance, MetaAny_140548580* pArgs);   // 0x00000001408AD860

// 0x000000014086FA40
MetaAny_140548580 sub_000000014086FA40(MetaAny_140548580 tInstance, MetaAny_140548580* pArgs)
{
    return sub_00000001408AD860(static_cast<MetaAny_140548580&&>(tInstance), pArgs);
}
