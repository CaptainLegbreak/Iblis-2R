// EnTT meta: meta_any::try_cast for one type (the type behind 0x14063DF40). Written by contrib/families/anycast.py.
struct StringView_1408365F0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408365F0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408365F0 tName;     // 0x08
    TypeInfo_1408365F0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408365F0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408365F0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1408365F0& other) const { return nId == other.nId; }
};
int sub_000000014053D2C0();   // 0x000000014053D2C0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1408365F0 GetTypeInfo_1408365F0()
{
    const unsigned int nIndex = sub_000000014053D2C0();
    const unsigned int nId = sub_000000014053D2C0();
    return TypeInfo_1408365F0(nIndex, nId, StringView_1408365F0{});
}

struct Object_14063DF40;
Object_14063DF40* sub_000000014063DF40();   // 0x000000014063DF40

// The meta type node as this function reads it: its type info first.
struct TypeNode_1408365F0
{
    TypeInfo_1408365F0 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1408365F0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408365F0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1408365F0;
typedef const void* (*AnyVtable_1408365F0)(int nOp, const Any_1408365F0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1408365F0
{
    AnyVtable_1408365F0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1408365F0* pNode;      // 0x20

    TypeInfo_1408365F0 Type() const
    {
        TypeInfo_1408365F0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1408365F0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1408365F0
{
    TypeInfo_1408365F0 tInfo;
};
inline BaseNode_1408365F0* FindBase_1408365F0(const IsBase_1408365F0& tPredicate, TypeNode_1408365F0* pNode)
{
    return reinterpret_cast<BaseNode_1408365F0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1408365F0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x00000001408365F0
const void* sub_00000001408365F0(const Any_1408365F0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1408365F0 tInfo = ((TypeNode_1408365F0*)sub_000000014063DF40())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1408365F0 tStored = pAny->Type();
            return tStored == GetTypeInfo_1408365F0() ? pAny->Data() : nullptr;
        }
        BaseNode_1408365F0* pBase = FindBase_1408365F0(IsBase_1408365F0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
