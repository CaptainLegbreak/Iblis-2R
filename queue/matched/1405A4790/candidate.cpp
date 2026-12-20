// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405794B0). Written by contrib/families/anycast.py.
struct StringView_1405A4790
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405A4790
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405A4790 tName;     // 0x08
    TypeInfo_1405A4790() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405A4790(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405A4790 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405A4790& other) const { return nId == other.nId; }
};
int sub_000000014059B090();   // 0x000000014059B090

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405A4790 GetTypeInfo_1405A4790()
{
    const unsigned int nIndex = sub_000000014059B090();
    const unsigned int nId = sub_000000014059B090();
    return TypeInfo_1405A4790(nIndex, nId, StringView_1405A4790{});
}

struct Object_1405794B0;
Object_1405794B0* sub_00000001405794B0();   // 0x00000001405794B0

// The meta type node as this function reads it: its type info first.
struct TypeNode_1405A4790
{
    TypeInfo_1405A4790 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1405A4790
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405A4790
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1405A4790;
typedef const void* (*AnyVtable_1405A4790)(int nOp, const Any_1405A4790* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1405A4790
{
    AnyVtable_1405A4790 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1405A4790* pNode;      // 0x20

    TypeInfo_1405A4790 Type() const
    {
        TypeInfo_1405A4790 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1405A4790 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1405A4790
{
    TypeInfo_1405A4790 tInfo;
};
inline BaseNode_1405A4790* FindBase_1405A4790(const IsBase_1405A4790& tPredicate, TypeNode_1405A4790* pNode)
{
    return reinterpret_cast<BaseNode_1405A4790*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1405A4790*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001405A4790
const void* sub_00000001405A4790(const Any_1405A4790* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1405A4790 tInfo = ((TypeNode_1405A4790*)sub_00000001405794B0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1405A4790 tStored = pAny->Type();
            return tStored == GetTypeInfo_1405A4790() ? pAny->Data() : nullptr;
        }
        BaseNode_1405A4790* pBase = FindBase_1405A4790(IsBase_1405A4790{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
