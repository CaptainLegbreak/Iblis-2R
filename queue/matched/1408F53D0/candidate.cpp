// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_1408F53D0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408F53D0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408F53D0 tName;     // 0x08
};

struct Any_1408F5B70;
const void* sub_00000001408F5B70(const Any_1408F5B70* pAny);   // 0x00000001408F5B70

struct TypeDesc_1408E7130;
const TypeDesc_1408E7130* sub_00000001408E7130();   // 0x00000001408E7130

struct Key_14060B830;
struct Tree_14060B830;
struct Link_14060B830;
Link_14060B830* sub_000000014060B830(Key_14060B830* pKey, Tree_14060B830* pTree);   // 0x000000014060B830

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_1408F53D0;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1408F53D0
{
    TypeInfo_1408F53D0 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_1408F53D0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_1408F53D0 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408F53D0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1408F53D0)(int nOp, const MetaAny_1408F53D0* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1408F53D0
{
    AnyVtable_1408F53D0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1408F53D0* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_1408F53D0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_1408F53D0()
    {
        if (pNode)
        {
            void (*pfnDtor)(void*) = pNode->pfnDtor;
            if (pfnDtor)
                pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        }
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

template <class T>
inline void Swap_1408F53D0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_1408F53D0(MetaAny_1408F53D0& lhs, MetaAny_1408F53D0& rhs)
{
    sub_00000001401AE050((Callable_1401AE050*)&lhs, (Callable_1401AE050*)&rhs);
    Swap_1408F53D0(lhs.pVtable, rhs.pVtable);
    Swap_1408F53D0(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_1408F53D0
{
    TypeInfo_1408F53D0 tInfo;
};
inline ConvNode_1408F53D0* FindConv_1408F53D0(const IsConv_1408F53D0& tPredicate, TypeNode_1408F53D0* pNode)
{
    return reinterpret_cast<ConvNode_1408F53D0*>(sub_000000014060B830(
        reinterpret_cast<Key_14060B830*>(const_cast<IsConv_1408F53D0*>(&tPredicate)), reinterpret_cast<Tree_14060B830*>(pNode)));
}

// 0x00000001408F53D0
bool sub_00000001408F53D0(MetaAny_1408F53D0* pAny)
{
    if (sub_00000001408F5B70(reinterpret_cast<const Any_1408F5B70*>(pAny)))
        return true;
    if (TypeNode_1408F53D0* pNode = pAny->pNode)
    {
        ConvNode_1408F53D0* pConv = FindConv_1408F53D0(
            IsConv_1408F53D0{ ((TypeNode_1408F53D0*)sub_00000001408E7130())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_1408F53D0 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_1408F53D0 tConverted = pfnConv(pAny->Data());
            SwapAny_1408F53D0(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
