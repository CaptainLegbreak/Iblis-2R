// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_140687230
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140687230
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140687230 tName;     // 0x08
};

struct Any_140686DD0;
const void* sub_0000000140686DD0(const Any_140686DD0* pAny);   // 0x0000000140686DD0

struct Object_140677E50;
Object_140677E50* sub_0000000140677E50();   // 0x0000000140677E50

struct Key_1404DA570;
struct Tree_1404DA570;
struct Link_1404DA570;
Link_1404DA570* sub_00000001404DA570(Key_1404DA570* pKey, Tree_1404DA570* pTree);   // 0x00000001404DA570

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_140687230;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140687230
{
    TypeInfo_140687230 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_140687230
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_140687230 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_140687230
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140687230)(int nOp, const MetaAny_140687230* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140687230
{
    AnyVtable_140687230 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140687230* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_140687230 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_140687230()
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
inline void Swap_140687230(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_140687230(MetaAny_140687230& lhs, MetaAny_140687230& rhs)
{
    sub_0000000140170700((Callable_140170700*)&lhs, (Callable_140170700*)&rhs);
    Swap_140687230(lhs.pVtable, rhs.pVtable);
    Swap_140687230(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_140687230
{
    TypeInfo_140687230 tInfo;
};
inline ConvNode_140687230* FindConv_140687230(const IsConv_140687230& tPredicate, TypeNode_140687230* pNode)
{
    return reinterpret_cast<ConvNode_140687230*>(sub_00000001404DA570(
        reinterpret_cast<Key_1404DA570*>(const_cast<IsConv_140687230*>(&tPredicate)), reinterpret_cast<Tree_1404DA570*>(pNode)));
}

// 0x0000000140687230
bool sub_0000000140687230(MetaAny_140687230* pAny)
{
    if (sub_0000000140686DD0(reinterpret_cast<const Any_140686DD0*>(pAny)))
        return true;
    if (TypeNode_140687230* pNode = pAny->pNode)
    {
        ConvNode_140687230* pConv = FindConv_140687230(
            IsConv_140687230{ ((TypeNode_140687230*)sub_0000000140677E50())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_140687230 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_140687230 tConverted = pfnConv(pAny->Data());
            SwapAny_140687230(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
