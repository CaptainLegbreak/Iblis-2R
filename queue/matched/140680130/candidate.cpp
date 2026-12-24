// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance (inlined here), allow_cast the
// value, store the value's cast into the member. Both arguments are taken by value and destroyed here.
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
    TypeInfo_1405CA280() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405CA280(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405CA280 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405CA280& other) const { return nId == other.nId; }
};

int sub_0000000140685CF0();   // 0x0000000140685CF0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405CA280 GetTypeInfo_140680130()
{
    const unsigned int nIndex = sub_0000000140685CF0();
    const unsigned int nId = sub_0000000140685CF0();
    return TypeInfo_1405CA280(nIndex, nId, StringView_1405CA280{});
}

struct MetaAny_1405CA280;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1405CA280
{
    TypeInfo_1405CA280 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140680130
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    void* (*pfnCast)(void* pInstance);   // 0x18
};

enum AnyOperation_1405CA280
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

typedef void* (*AnyVtable_1405CA280)(int nOp, const MetaAny_1405CA280* pAny, void* pOther);

// The find_if predicate: it captures the type info by value.
struct IsBase_140680130
{
    TypeInfo_1405CA280 tInfo;
};
inline BaseNode_140680130* FindBase_140680130(const IsBase_140680130& tPredicate, TypeNode_1405CA280* pNode)
{
    return reinterpret_cast<BaseNode_140680130*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140680130*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

struct Object_1406774C0;
Object_1406774C0* sub_00000001406774C0();   // 0x00000001406774C0

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1405CA280
{
    AnyVtable_1405CA280 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1405CA280* pNode;      // 0x20

    TypeInfo_1405CA280 Type() const
    {
        TypeInfo_1405CA280 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }

    void* Data()
    {
        AnyVtable_1405CA280 pfn = pfnVtable;
        return pfn(ANY_OP_REF, this, nullptr);
    }

    static __forceinline void* AnyCast(MetaAny_1405CA280* pAny)
    {
        return pAny->Type() == GetTypeInfo_140680130() ? pAny->Data() : nullptr;
    }
    __forceinline void* TryCast()
    {
        if (pNode)
        {
            const TypeInfo_1405CA280 tInfo = ((TypeNode_1405CA280*)sub_00000001406774C0())->tInfo;
            if (pNode->tInfo == tInfo)
            {
                return AnyCast(this);
            }
            {
                const IsBase_140680130 tPredicate{ tInfo };
                if (BaseNode_140680130* pBase = FindBase_140680130(tPredicate, pNode))
                {
                    void* (*pfnCast)(void*) = pBase->pfnCast;
                    return pfnCast(Data());
                }
            }
        }
        return nullptr;
    }

    __forceinline ~MetaAny_1405CA280()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140680130
{
    MetaAny_1405CA280 tAny;
    MetaAny_1405CA280* operator->() { return &tAny; }
};

bool sub_00000001405CA280(MetaAny_1405CA280* pAny);   // 0x00000001405CA280
struct Any_1405CCF20;
const void* sub_00000001405CCF20(const Any_1405CCF20* pAny);   // 0x00000001405CCF20

// The class as this setter sees it: the member at 0x0.
struct Class_140680130
{
    int tMember;
};

// 0x0000000140680130
bool sub_0000000140680130(MetaHandle_140680130 tInstance, MetaAny_1405CA280 tValue)
{
    Class_140680130* pClass = (Class_140680130*)tInstance.tAny.TryCast();
    if (pClass && sub_00000001405CA280(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_00000001405CCF20(reinterpret_cast<const Any_1405CCF20*>(&tValue)));
        return true;
    }
    return false;
}
