// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_1405A45B0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405A45B0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405A45B0 tName;     // 0x08
};

struct Any_1405BD150;
const void* sub_00000001405BD150(const Any_1405BD150* pAny);   // 0x00000001405BD150

struct Object_1405795C0;
Object_1405795C0* sub_00000001405795C0();   // 0x00000001405795C0

struct Key_140548DC0;
struct Tree_140548DC0;
struct Link_140548DC0;
Link_140548DC0* sub_0000000140548DC0(Key_140548DC0* pKey, Tree_140548DC0* pTree);   // 0x0000000140548DC0

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_1405A45B0;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1405A45B0
{
    TypeInfo_1405A45B0 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_1405A45B0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_1405A45B0 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405A45B0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1405A45B0)(int nOp, const MetaAny_1405A45B0* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1405A45B0
{
    AnyVtable_1405A45B0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1405A45B0* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_1405A45B0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_1405A45B0()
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
inline void Swap_1405A45B0(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_1405A45B0(MetaAny_1405A45B0& lhs, MetaAny_1405A45B0& rhs)
{
    sub_00000001401AE050((Callable_1401AE050*)&lhs, (Callable_1401AE050*)&rhs);
    Swap_1405A45B0(lhs.pVtable, rhs.pVtable);
    Swap_1405A45B0(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_1405A45B0
{
    TypeInfo_1405A45B0 tInfo;
};
inline ConvNode_1405A45B0* FindConv_1405A45B0(const IsConv_1405A45B0& tPredicate, TypeNode_1405A45B0* pNode)
{
    return reinterpret_cast<ConvNode_1405A45B0*>(sub_0000000140548DC0(
        reinterpret_cast<Key_140548DC0*>(const_cast<IsConv_1405A45B0*>(&tPredicate)), reinterpret_cast<Tree_140548DC0*>(pNode)));
}

// 0x00000001405A45B0
bool sub_00000001405A45B0(MetaAny_1405A45B0* pAny)
{
    if (sub_00000001405BD150(reinterpret_cast<const Any_1405BD150*>(pAny)))
        return true;
    if (TypeNode_1405A45B0* pNode = pAny->pNode)
    {
        ConvNode_1405A45B0* pConv = FindConv_1405A45B0(
            IsConv_1405A45B0{ ((TypeNode_1405A45B0*)sub_00000001405795C0())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_1405A45B0 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_1405A45B0 tConverted = pfnConv(pAny->Data());
            SwapAny_1405A45B0(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
