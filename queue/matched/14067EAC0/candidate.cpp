// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance (inlined here), allow_cast the
// value, store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_1406878C0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1406878C0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406878C0 tName;     // 0x08
    TypeInfo_1406878C0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1406878C0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406878C0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1406878C0& other) const { return nId == other.nId; }
};

int sub_000000014052B6D0();   // 0x000000014052B6D0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1406878C0 GetTypeInfo_14067EAC0()
{
    const unsigned int nIndex = sub_000000014052B6D0();
    const unsigned int nId = sub_000000014052B6D0();
    return TypeInfo_1406878C0(nIndex, nId, StringView_1406878C0{});
}

struct MetaAny_1406878C0;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1406878C0
{
    TypeInfo_1406878C0 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_14067EAC0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    void* (*pfnCast)(void* pInstance);   // 0x18
};

enum AnyOperation_1406878C0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

typedef void* (*AnyVtable_1406878C0)(int nOp, const MetaAny_1406878C0* pAny, void* pOther);

// The find_if predicate: it captures the type info by value.
struct IsBase_14067EAC0
{
    TypeInfo_1406878C0 tInfo;
};
inline BaseNode_14067EAC0* FindBase_14067EAC0(const IsBase_14067EAC0& tPredicate, TypeNode_1406878C0* pNode)
{
    return reinterpret_cast<BaseNode_14067EAC0*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_14067EAC0*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

struct Descriptor_140677900;
Descriptor_140677900* sub_0000000140677900();   // 0x0000000140677900

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1406878C0
{
    AnyVtable_1406878C0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1406878C0* pNode;      // 0x20

    TypeInfo_1406878C0 Type() const
    {
        TypeInfo_1406878C0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }

    void* Data()
    {
        AnyVtable_1406878C0 pfn = pfnVtable;
        return pfn(ANY_OP_REF, this, nullptr);
    }

    static __forceinline void* AnyCast(MetaAny_1406878C0* pAny)
    {
        return pAny->Type() == GetTypeInfo_14067EAC0() ? pAny->Data() : nullptr;
    }
    __forceinline void* TryCast()
    {
        if (pNode)
        {
            const TypeInfo_1406878C0 tInfo = ((TypeNode_1406878C0*)sub_0000000140677900())->tInfo;
            if (pNode->tInfo == tInfo)
            {
                return AnyCast(this);
            }
            {
                const IsBase_14067EAC0 tPredicate{ tInfo };
                if (BaseNode_14067EAC0* pBase = FindBase_14067EAC0(tPredicate, pNode))
                {
                    void* (*pfnCast)(void*) = pBase->pfnCast;
                    return pfnCast(Data());
                }
            }
        }
        return nullptr;
    }

    __forceinline ~MetaAny_1406878C0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067EAC0
{
    MetaAny_1406878C0 tAny;
    MetaAny_1406878C0* operator->() { return &tAny; }
};

bool sub_00000001406878C0(MetaAny_1406878C0* pAny);   // 0x00000001406878C0
struct Any_14068A210;
const void* sub_000000014068A210(const Any_14068A210* pAny);   // 0x000000014068A210

// The class as this setter sees it: the member at 0x0.
struct Class_14067EAC0
{
    int tMember;
};

// 0x000000014067EAC0
bool sub_000000014067EAC0(MetaHandle_14067EAC0 tInstance, MetaAny_1406878C0 tValue)
{
    Class_14067EAC0* pClass = (Class_14067EAC0*)tInstance.tAny.TryCast();
    if (pClass && sub_00000001406878C0(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_000000014068A210(reinterpret_cast<const Any_14068A210*>(&tValue)));
        return true;
    }
    return false;
}
