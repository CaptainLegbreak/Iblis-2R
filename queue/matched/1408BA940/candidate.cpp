// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
struct StringView_1408BA940
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408BA940
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408BA940 tName;     // 0x08
};

struct Any_1406F6BC0;
const void* sub_00000001406F6BC0(const Any_1406F6BC0* pAny);   // 0x00000001406F6BC0

struct Object_1406E7970;
Object_1406E7970* sub_00000001406E7970();   // 0x00000001406E7970

struct Key_140548DC0;
struct Tree_140548DC0;
struct Link_140548DC0;
Link_140548DC0* sub_0000000140548DC0(Key_140548DC0* pKey, Tree_140548DC0* pTree);   // 0x0000000140548DC0

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_1408BA940;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1408BA940
{
    TypeInfo_1408BA940 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_1408BA940
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_1408BA940 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408BA940
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1408BA940)(int nOp, const MetaAny_1408BA940* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1408BA940
{
    AnyVtable_1408BA940 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1408BA940* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_1408BA940 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_1408BA940()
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
inline void Swap_1408BA940(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_1408BA940(MetaAny_1408BA940& lhs, MetaAny_1408BA940& rhs)
{
    sub_00000001401AE050((Callable_1401AE050*)&lhs, (Callable_1401AE050*)&rhs);
    Swap_1408BA940(lhs.pVtable, rhs.pVtable);
    Swap_1408BA940(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_1408BA940
{
    TypeInfo_1408BA940 tInfo;
};
inline ConvNode_1408BA940* FindConv_1408BA940(const IsConv_1408BA940& tPredicate, TypeNode_1408BA940* pNode)
{
    return reinterpret_cast<ConvNode_1408BA940*>(sub_0000000140548DC0(
        reinterpret_cast<Key_140548DC0*>(const_cast<IsConv_1408BA940*>(&tPredicate)), reinterpret_cast<Tree_140548DC0*>(pNode)));
}

// 0x00000001408BA940
bool sub_00000001408BA940(MetaAny_1408BA940* pAny)
{
    if (sub_00000001406F6BC0(reinterpret_cast<const Any_1406F6BC0*>(pAny)))
        return true;
    if (TypeNode_1408BA940* pNode = pAny->pNode)
    {
        ConvNode_1408BA940* pConv = FindConv_1408BA940(
            IsConv_1408BA940{ ((TypeNode_1408BA940*)sub_00000001406E7970())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_1408BA940 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_1408BA940 tConverted = pfnConv(pAny->Data());
            SwapAny_1408BA940(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
