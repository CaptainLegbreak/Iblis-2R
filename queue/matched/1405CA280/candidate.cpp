// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_1405CA280
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405CA280
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405CA280 tName;     // 0x08
};

struct Any_1405CCF20;
const void* sub_00000001405CCF20(const Any_1405CCF20* pAny);   // 0x00000001405CCF20

struct Object_1405BA750;
Object_1405BA750* sub_00000001405BA750();   // 0x00000001405BA750

struct Key_1404DA570;
struct Tree_1404DA570;
struct Link_1404DA570;
Link_1404DA570* sub_00000001404DA570(Key_1404DA570* pKey, Tree_1404DA570* pTree);   // 0x00000001404DA570

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_1405CA280;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1405CA280
{
    TypeInfo_1405CA280 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_1405CA280
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_1405CA280 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405CA280
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1405CA280)(int nOp, const MetaAny_1405CA280* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1405CA280
{
    AnyVtable_1405CA280 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1405CA280* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_1405CA280 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_1405CA280()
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
inline void Swap_1405CA280(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_1405CA280(MetaAny_1405CA280& lhs, MetaAny_1405CA280& rhs)
{
    sub_0000000140170700((Callable_140170700*)&lhs, (Callable_140170700*)&rhs);
    Swap_1405CA280(lhs.pVtable, rhs.pVtable);
    Swap_1405CA280(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_1405CA280
{
    TypeInfo_1405CA280 tInfo;
};
inline ConvNode_1405CA280* FindConv_1405CA280(const IsConv_1405CA280& tPredicate, TypeNode_1405CA280* pNode)
{
    return reinterpret_cast<ConvNode_1405CA280*>(sub_00000001404DA570(
        reinterpret_cast<Key_1404DA570*>(const_cast<IsConv_1405CA280*>(&tPredicate)), reinterpret_cast<Tree_1404DA570*>(pNode)));
}

// 0x00000001405CA280
bool sub_00000001405CA280(MetaAny_1405CA280* pAny)
{
    if (sub_00000001405CCF20(reinterpret_cast<const Any_1405CCF20*>(pAny)))
        return true;
    if (TypeNode_1405CA280* pNode = pAny->pNode)
    {
        ConvNode_1405CA280* pConv = FindConv_1405CA280(
            IsConv_1405CA280{ ((TypeNode_1405CA280*)sub_00000001405BA750())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_1405CA280 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_1405CA280 tConverted = pfnConv(pAny->Data());
            SwapAny_1405CA280(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
