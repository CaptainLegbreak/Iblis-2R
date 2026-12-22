// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance (inlined here), allow_cast the
// value, store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_1406F74F0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1406F74F0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406F74F0 tName;     // 0x08
    TypeInfo_1406F74F0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1406F74F0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406F74F0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1406F74F0& other) const { return nId == other.nId; }
};

int sub_000000014059A000();   // 0x000000014059A000

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1406F74F0 GetTypeInfo_1406EE6F0()
{
    const unsigned int nIndex = sub_000000014059A000();
    const unsigned int nId = sub_000000014059A000();
    return TypeInfo_1406F74F0(nIndex, nId, StringView_1406F74F0{});
}

struct MetaAny_1406F74F0;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1406F74F0
{
    TypeInfo_1406F74F0 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1406EE6F0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    void* (*pfnCast)(void* pInstance);   // 0x18
};

enum AnyOperation_1406F74F0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

typedef void* (*AnyVtable_1406F74F0)(int nOp, const MetaAny_1406F74F0* pAny, void* pOther);

// The find_if predicate: it captures the type info by value.
struct IsBase_1406EE6F0
{
    TypeInfo_1406F74F0 tInfo;
};
inline BaseNode_1406EE6F0* FindBase_1406EE6F0(const IsBase_1406EE6F0& tPredicate, TypeNode_1406F74F0* pNode)
{
    return reinterpret_cast<BaseNode_1406EE6F0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1406EE6F0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

struct Descriptor_1406E7530;
Descriptor_1406E7530* sub_00000001406E7530();   // 0x00000001406E7530

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1406F74F0
{
    AnyVtable_1406F74F0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1406F74F0* pNode;      // 0x20

    TypeInfo_1406F74F0 Type() const
    {
        TypeInfo_1406F74F0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }

    void* Data()
    {
        AnyVtable_1406F74F0 pfn = pfnVtable;
        return pfn(ANY_OP_REF, this, nullptr);
    }

    static __forceinline void* AnyCast(MetaAny_1406F74F0* pAny)
    {
        return pAny->Type() == GetTypeInfo_1406EE6F0() ? pAny->Data() : nullptr;
    }
    __forceinline void* TryCast()
    {
        if (pNode)
        {
            const TypeInfo_1406F74F0 tInfo = ((TypeNode_1406F74F0*)sub_00000001406E7530())->tInfo;
            if (pNode->tInfo == tInfo)
            {
                return AnyCast(this);
            }
            {
                const IsBase_1406EE6F0 tPredicate{ tInfo };
                if (BaseNode_1406EE6F0* pBase = FindBase_1406EE6F0(tPredicate, pNode))
                {
                    void* (*pfnCast)(void*) = pBase->pfnCast;
                    return pfnCast(Data());
                }
            }
        }
        return nullptr;
    }

    __forceinline ~MetaAny_1406F74F0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EE6F0
{
    MetaAny_1406F74F0 tAny;
    MetaAny_1406F74F0* operator->() { return &tAny; }
};

bool sub_00000001406F74F0(MetaAny_1406F74F0* pAny);   // 0x00000001406F74F0
struct Any_1406F9E40;
const void* sub_00000001406F9E40(const Any_1406F9E40* pAny);   // 0x00000001406F9E40

// The class as this setter sees it: the member at 0x0.
struct Class_1406EE6F0
{
    int tMember;
};

// 0x00000001406EE6F0
bool sub_00000001406EE6F0(MetaHandle_1406EE6F0 tInstance, MetaAny_1406F74F0 tValue)
{
    Class_1406EE6F0* pClass = (Class_1406EE6F0*)tInstance.tAny.TryCast();
    if (pClass && sub_00000001406F74F0(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_00000001406F9E40(reinterpret_cast<const Any_1406F9E40*>(&tValue)));
        return true;
    }
    return false;
}
