// EnTT meta: meta_any::allow_cast for one type: a direct cast, or a conversion assigned back into the any.
// Written by contrib/families/allowcast.py.
// iblis: std:c++17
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

struct Any_140548CE0;
const void* sub_0000000140548CE0(const Any_140548CE0* pAny);   // 0x0000000140548CE0

struct Object_1405452E0;
Object_1405452E0* sub_00000001405452E0();   // 0x00000001405452E0

struct Key_140548DC0;
struct Tree_140548DC0;
struct Link_140548DC0;
Link_140548DC0* sub_0000000140548DC0(Key_140548DC0* pKey, Tree_140548DC0* pTree);   // 0x0000000140548DC0

struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

struct MetaAny_140548580;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140548580
{
    TypeInfo_140548580 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

// A conversion link: its conversion function at +0x18.
struct ConvNode_140548580
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    MetaAny_140548580 (*pfnConv)(const void* pInstance);   // 0x18
};

enum AnyOperation_140548580
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140548580)(int nOp, const MetaAny_140548580* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140548580
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140548580* pNode;      // 0x20

    const void* Data() const
    {
        AnyVtable_140548580 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
    ~MetaAny_140548580()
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
inline void Swap_140548580(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

inline void SwapAny_140548580(MetaAny_140548580& lhs, MetaAny_140548580& rhs)
{
    sub_00000001401AE050((Callable_1401AE050*)&lhs, (Callable_1401AE050*)&rhs);
    Swap_140548580(lhs.pVtable, rhs.pVtable);
    Swap_140548580(lhs.pNode, rhs.pNode);
}

// The find_if predicate: it captures the type info by value.
struct IsConv_140548580
{
    TypeInfo_140548580 tInfo;
};
inline ConvNode_140548580* FindConv_140548580(const IsConv_140548580& tPredicate, TypeNode_140548580* pNode)
{
    return reinterpret_cast<ConvNode_140548580*>(sub_0000000140548DC0(
        reinterpret_cast<Key_140548DC0*>(const_cast<IsConv_140548580*>(&tPredicate)), reinterpret_cast<Tree_140548DC0*>(pNode)));
}

// 0x0000000140548580
bool sub_0000000140548580(MetaAny_140548580* pAny)
{
    if (sub_0000000140548CE0(reinterpret_cast<const Any_140548CE0*>(pAny)))
        return true;
    if (TypeNode_140548580* pNode = pAny->pNode)
    {
        ConvNode_140548580* pConv = FindConv_140548580(
            IsConv_140548580{ ((TypeNode_140548580*)sub_00000001405452E0())->tInfo }, pNode);
        if (pConv)
        {
            MetaAny_140548580 (*pfnConv)(const void*) = pConv->pfnConv;
            MetaAny_140548580 tConverted = pfnConv(pAny->Data());
            SwapAny_140548580(tConverted, *pAny);
            return true;
        }
    }
    return false;
}
