// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_140639960
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140639960
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140639960 tName;     // 0x08
};

struct Any_14063C7B0;
const void* sub_000000014063C7B0(const Any_14063C7B0* pAny);   // 0x000000014063C7B0

struct Object_14062A830;
Object_14062A830* sub_000000014062A830();   // 0x000000014062A830

struct Key_14060B830;
struct Tree_14060B830;
struct Link_14060B830;
Link_14060B830* sub_000000014060B830(Key_14060B830* pKey, Tree_14060B830* pTree);   // 0x000000014060B830

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140639960;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140639960
{
    TypeInfo_140639960 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_140639960
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_140639960 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_140639960
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140639960)(int nOp, const MetaAny_140639960* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140639960
{
    AnyVtable_140639960 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140639960* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_140639960 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_140639960()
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
inline void Swap_140639960(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_140639960(MetaAny_140639960& lhs, MetaAny_140639960& rhs)
{
    sub_00000001401AE050((Callable_1401AE050*)&lhs, (Callable_1401AE050*)&rhs);
    Swap_140639960(lhs.pVtable, rhs.pVtable);
    Swap_140639960(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_140639960
{
    TypeInfo_140639960 tInfo;
};
inline ConvNode_140639960* FindConv_140639960(const IsConv_140639960& tPredicate, TypeNode_140639960* pNode)
{
    return reinterpret_cast<ConvNode_140639960*>(sub_000000014060B830(
        reinterpret_cast<Key_14060B830*>(const_cast<IsConv_140639960*>(&tPredicate)), reinterpret_cast<Tree_14060B830*>(pNode)));
}

// 0x0000000140639960
bool sub_0000000140639960(MetaAny_140639960* pAny)
{
    if (sub_000000014063C7B0(reinterpret_cast<const Any_14063C7B0*>(pAny)))
        return true;
    if (TypeNode_140639960* pNode = pAny->pNode)
    {
        ConvNode_140639960* pConv = FindConv_140639960(
            IsConv_140639960{ ((TypeNode_140639960*)sub_000000014062A830())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_140639960 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_140639960 tConverted = pfnConv(pAny->Data());
            SwapAny_140639960(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
