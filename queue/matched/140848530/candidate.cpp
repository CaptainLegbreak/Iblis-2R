// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_140848530
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140848530
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140848530 tName;     // 0x08
};

struct Any_140851010;
const void* sub_0000000140851010(const Any_140851010* pAny);   // 0x0000000140851010

struct Object_140819250;
Object_140819250* sub_0000000140819250();   // 0x0000000140819250

struct Key_1404DA570;
struct Tree_1404DA570;
struct Link_1404DA570;
Link_1404DA570* sub_00000001404DA570(Key_1404DA570* pKey, Tree_1404DA570* pTree);   // 0x00000001404DA570

struct Callable_140170700;
void sub_0000000140170700(Callable_140170700* pFirst, Callable_140170700* pSecond);   // 0x0000000140170700

struct MetaAny_140848530;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140848530
{
    TypeInfo_140848530 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_140848530
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_140848530 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_140848530
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140848530)(int nOp, const MetaAny_140848530* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140848530
{
    AnyVtable_140848530 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140848530* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_140848530 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_140848530()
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
inline void Swap_140848530(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_140848530(MetaAny_140848530& lhs, MetaAny_140848530& rhs)
{
    sub_0000000140170700((Callable_140170700*)&lhs, (Callable_140170700*)&rhs);
    Swap_140848530(lhs.pVtable, rhs.pVtable);
    Swap_140848530(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_140848530
{
    TypeInfo_140848530 tInfo;
};
inline ConvNode_140848530* FindConv_140848530(const IsConv_140848530& tPredicate, TypeNode_140848530* pNode)
{
    return reinterpret_cast<ConvNode_140848530*>(sub_00000001404DA570(
        reinterpret_cast<Key_1404DA570*>(const_cast<IsConv_140848530*>(&tPredicate)), reinterpret_cast<Tree_1404DA570*>(pNode)));
}

// 0x0000000140848530
bool sub_0000000140848530(MetaAny_140848530* pAny)
{
    if (sub_0000000140851010(reinterpret_cast<const Any_140851010*>(pAny)))
        return true;
    if (TypeNode_140848530* pNode = pAny->pNode)
    {
        ConvNode_140848530* pConv = FindConv_140848530(
            IsConv_140848530{ ((TypeNode_140848530*)sub_0000000140819250())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_140848530 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_140848530 tConverted = pfnConv(pAny->Data());
            SwapAny_140848530(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
