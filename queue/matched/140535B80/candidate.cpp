// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_140535B80
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140535B80
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140535B80 tName;     // 0x08
};

struct Any_14054E3E0;
const void* sub_000000014054E3E0(const Any_14054E3E0* pAny);   // 0x000000014054E3E0

struct Object_14050ADD0;
Object_14050ADD0* sub_000000014050ADD0();   // 0x000000014050ADD0

struct Key_1404DA570;
struct Tree_1404DA570;
struct Link_1404DA570;
Link_1404DA570* sub_00000001404DA570(Key_1404DA570* pKey, Tree_1404DA570* pTree);   // 0x00000001404DA570

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_140535B80;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140535B80
{
    TypeInfo_140535B80 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_140535B80
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_140535B80 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_140535B80
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140535B80)(int nOp, const MetaAny_140535B80* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140535B80
{
    AnyVtable_140535B80 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140535B80* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_140535B80 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_140535B80()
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
inline void Swap_140535B80(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_140535B80(MetaAny_140535B80& lhs, MetaAny_140535B80& rhs)
{
    sub_0000000140170700((Callable_140170700*)&lhs, (Callable_140170700*)&rhs);
    Swap_140535B80(lhs.pVtable, rhs.pVtable);
    Swap_140535B80(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_140535B80
{
    TypeInfo_140535B80 tInfo;
};
inline ConvNode_140535B80* FindConv_140535B80(const IsConv_140535B80& tPredicate, TypeNode_140535B80* pNode)
{
    return reinterpret_cast<ConvNode_140535B80*>(sub_00000001404DA570(
        reinterpret_cast<Key_1404DA570*>(const_cast<IsConv_140535B80*>(&tPredicate)), reinterpret_cast<Tree_1404DA570*>(pNode)));
}

// 0x0000000140535B80
bool sub_0000000140535B80(MetaAny_140535B80* pAny)
{
    if (sub_000000014054E3E0(reinterpret_cast<const Any_14054E3E0*>(pAny)))
        return true;
    if (TypeNode_140535B80* pNode = pAny->pNode)
    {
        ConvNode_140535B80* pConv = FindConv_140535B80(
            IsConv_140535B80{ ((TypeNode_140535B80*)sub_000000014050ADD0())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_140535B80 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_140535B80 tConverted = pfnConv(pAny->Data());
            SwapAny_140535B80(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
