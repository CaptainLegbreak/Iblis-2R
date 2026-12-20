// EnTT meta: meta_any::try_cast for one type (the type behind 0x1406E6A90). Written by contrib/families/anycast.py.
struct StringView_1406F8670
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1406F8670
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406F8670 tName;     // 0x08
    TypeInfo_1406F8670() : nIndex(0), nId(0), tName() {}
    TypeInfo_1406F8670(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406F8670 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1406F8670& other) const { return nId == other.nId; }
};
int sub_000000014053F380();   // 0x000000014053F380

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1406F8670 GetTypeInfo_1406F8670()
{
    const unsigned int nIndex = sub_000000014053F380();
    const unsigned int nId = sub_000000014053F380();
    return TypeInfo_1406F8670(nIndex, nId, StringView_1406F8670{});
}

struct Object_1406E6A90;
Object_1406E6A90* sub_00000001406E6A90();   // 0x00000001406E6A90

// The meta type node as this function reads it: its type info first.
struct TypeNode_1406F8670
{
    TypeInfo_1406F8670 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1406F8670
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1406F8670
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1406F8670;
typedef const void* (*AnyVtable_1406F8670)(int nOp, const Any_1406F8670* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1406F8670
{
    AnyVtable_1406F8670 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1406F8670* pNode;      // 0x20

    TypeInfo_1406F8670 Type() const
    {
        TypeInfo_1406F8670 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1406F8670 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1406F8670
{
    TypeInfo_1406F8670 tInfo;
};
inline BaseNode_1406F8670* FindBase_1406F8670(const IsBase_1406F8670& tPredicate, TypeNode_1406F8670* pNode)
{
    return reinterpret_cast<BaseNode_1406F8670*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1406F8670*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x00000001406F8670
const void* sub_00000001406F8670(const Any_1406F8670* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1406F8670 tInfo = ((TypeNode_1406F8670*)sub_00000001406E6A90())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1406F8670 tStored = pAny->Type();
            return tStored == GetTypeInfo_1406F8670() ? pAny->Data() : nullptr;
        }
        BaseNode_1406F8670* pBase = FindBase_1406F8670(IsBase_1406F8670{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
