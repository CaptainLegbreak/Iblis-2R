// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance (inlined here), allow_cast the
// value, store the value's cast into the member. Both arguments are taken by value and destroyed here.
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
    TypeInfo_140548580() : nIndex(0), nId(0), tName() {}
    TypeInfo_140548580(unsigned int nIndexIn, unsigned int nIdIn, StringView_140548580 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140548580& other) const { return nId == other.nId; }
};

int sub_00000001406F59E0();   // 0x00000001406F59E0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140548580 GetTypeInfo_1406F08A0()
{
    const unsigned int nIndex = sub_00000001406F59E0();
    const unsigned int nId = sub_00000001406F59E0();
    return TypeInfo_140548580(nIndex, nId, StringView_140548580{});
}

struct MetaAny_140548580;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140548580
{
    TypeInfo_140548580 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1406F08A0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    void* (*pfnCast)(void* pInstance);   // 0x18
};

enum AnyOperation_140548580
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

typedef void* (*AnyVtable_140548580)(int nOp, const MetaAny_140548580* pAny, void* pOther);

// The find_if predicate: it captures the type info by value.
struct IsBase_1406F08A0
{
    TypeInfo_140548580 tInfo;
};
inline BaseNode_1406F08A0* FindBase_1406F08A0(const IsBase_1406F08A0& tPredicate, TypeNode_140548580* pNode)
{
    return reinterpret_cast<BaseNode_1406F08A0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1406F08A0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

struct Object_1406E6ED0;
Object_1406E6ED0* sub_00000001406E6ED0();   // 0x00000001406E6ED0

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140548580
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140548580* pNode;      // 0x20

    TypeInfo_140548580 Type() const
    {
        TypeInfo_140548580 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }

    void* Data()
    {
        AnyVtable_140548580 pfn = pfnVtable;
        return pfn(ANY_OP_REF, this, nullptr);
    }

    static __forceinline void* AnyCast(MetaAny_140548580* pAny)
    {
        return pAny->Type() == GetTypeInfo_1406F08A0() ? pAny->Data() : nullptr;
    }
    __forceinline void* TryCast()
    {
        if (pNode)
        {
            const TypeInfo_140548580 tInfo = ((TypeNode_140548580*)sub_00000001406E6ED0())->tInfo;
            if (pNode->tInfo == tInfo)
            {
                return AnyCast(this);
            }
            {
                const IsBase_1406F08A0 tPredicate{ tInfo };
                if (BaseNode_1406F08A0* pBase = FindBase_1406F08A0(tPredicate, pNode))
                {
                    void* (*pfnCast)(void*) = pBase->pfnCast;
                    return pfnCast(Data());
                }
            }
        }
        return nullptr;
    }

    __forceinline ~MetaAny_140548580()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406F08A0
{
    MetaAny_140548580 tAny;
    MetaAny_140548580* operator->() { return &tAny; }
};

bool sub_0000000140548580(MetaAny_140548580* pAny);   // 0x0000000140548580
struct Any_140548CE0;
const void* sub_0000000140548CE0(const Any_140548CE0* pAny);   // 0x0000000140548CE0

// The class as this setter sees it: the member at 0x0.
struct Class_1406F08A0
{
    int tMember;
};

// 0x00000001406F08A0
bool sub_00000001406F08A0(MetaHandle_1406F08A0 tInstance, MetaAny_140548580 tValue)
{
    Class_1406F08A0* pClass = (Class_1406F08A0*)tInstance.tAny.TryCast();
    if (pClass && sub_0000000140548580(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_0000000140548CE0(reinterpret_cast<const Any_140548CE0*>(&tValue)));
        return true;
    }
    return false;
}
