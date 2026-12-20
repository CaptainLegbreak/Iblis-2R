// EnTT meta: meta_any::try_cast for one type (the type behind 0x1406E7970). Written by contrib/families/anycast.py.
struct StringView_1406F6BC0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1406F6BC0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406F6BC0 tName;     // 0x08
    TypeInfo_1406F6BC0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1406F6BC0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406F6BC0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1406F6BC0& other) const { return nId == other.nId; }
};
int sub_00000001406F57A0();   // 0x00000001406F57A0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1406F6BC0 GetTypeInfo_1406F6BC0()
{
    const unsigned int nIndex = sub_00000001406F57A0();
    const unsigned int nId = sub_00000001406F57A0();
    return TypeInfo_1406F6BC0(nIndex, nId, StringView_1406F6BC0{});
}

struct Object_1406E7970;
Object_1406E7970* sub_00000001406E7970();   // 0x00000001406E7970

// The meta type node as this function reads it: its type info first.
struct TypeNode_1406F6BC0
{
    TypeInfo_1406F6BC0 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1406F6BC0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1406F6BC0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1406F6BC0;
typedef const void* (*AnyVtable_1406F6BC0)(int nOp, const Any_1406F6BC0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1406F6BC0
{
    AnyVtable_1406F6BC0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1406F6BC0* pNode;      // 0x20

    TypeInfo_1406F6BC0 Type() const
    {
        TypeInfo_1406F6BC0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1406F6BC0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1406F6BC0
{
    TypeInfo_1406F6BC0 tInfo;
};
inline BaseNode_1406F6BC0* FindBase_1406F6BC0(const IsBase_1406F6BC0& tPredicate, TypeNode_1406F6BC0* pNode)
{
    return reinterpret_cast<BaseNode_1406F6BC0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1406F6BC0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x00000001406F6BC0
const void* sub_00000001406F6BC0(const Any_1406F6BC0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1406F6BC0 tInfo = ((TypeNode_1406F6BC0*)sub_00000001406E7970())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1406F6BC0 tStored = pAny->Type();
            return tStored == GetTypeInfo_1406F6BC0() ? pAny->Data() : nullptr;
        }
        BaseNode_1406F6BC0* pBase = FindBase_1406F6BC0(IsBase_1406F6BC0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
