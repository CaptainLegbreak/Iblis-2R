// EnTT meta: meta_any::try_cast for one type (the type behind 0x1406E6760). Written by contrib/families/anycast.py.
struct StringView_1406F8830
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1406F8830
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406F8830 tName;     // 0x08
    TypeInfo_1406F8830() : nIndex(0), nId(0), tName() {}
    TypeInfo_1406F8830(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406F8830 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1406F8830& other) const { return nId == other.nId; }
};
int sub_000000014059B030();   // 0x000000014059B030

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1406F8830 GetTypeInfo_1406F8830()
{
    const unsigned int nIndex = sub_000000014059B030();
    const unsigned int nId = sub_000000014059B030();
    return TypeInfo_1406F8830(nIndex, nId, StringView_1406F8830{});
}

struct Object_1406E6760;
Object_1406E6760* sub_00000001406E6760();   // 0x00000001406E6760

// The meta type node as this function reads it: its type info first.
struct TypeNode_1406F8830
{
    TypeInfo_1406F8830 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1406F8830
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1406F8830
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1406F8830;
typedef const void* (*AnyVtable_1406F8830)(int nOp, const Any_1406F8830* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1406F8830
{
    AnyVtable_1406F8830 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1406F8830* pNode;      // 0x20

    TypeInfo_1406F8830 Type() const
    {
        TypeInfo_1406F8830 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1406F8830 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1406F8830
{
    TypeInfo_1406F8830 tInfo;
};
inline BaseNode_1406F8830* FindBase_1406F8830(const IsBase_1406F8830& tPredicate, TypeNode_1406F8830* pNode)
{
    return reinterpret_cast<BaseNode_1406F8830*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1406F8830*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x00000001406F8830
const void* sub_00000001406F8830(const Any_1406F8830* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1406F8830 tInfo = ((TypeNode_1406F8830*)sub_00000001406E6760())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1406F8830 tStored = pAny->Type();
            return tStored == GetTypeInfo_1406F8830() ? pAny->Data() : nullptr;
        }
        BaseNode_1406F8830* pBase = FindBase_1406F8830(IsBase_1406F8830{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
