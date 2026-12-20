// EnTT meta: meta_any::try_cast for one type (the type behind 0x1408E6CF0). Written by contrib/families/anycast.py.
struct StringView_1408F5A30
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408F5A30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408F5A30 tName;     // 0x08
    TypeInfo_1408F5A30() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408F5A30(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408F5A30 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1408F5A30& other) const { return nId == other.nId; }
};
int sub_00000001408F44D0();   // 0x00000001408F44D0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1408F5A30 GetTypeInfo_1408F5A30()
{
    const unsigned int nIndex = sub_00000001408F44D0();
    const unsigned int nId = sub_00000001408F44D0();
    return TypeInfo_1408F5A30(nIndex, nId, StringView_1408F5A30{});
}

struct Object_1408E6CF0;
Object_1408E6CF0* sub_00000001408E6CF0();   // 0x00000001408E6CF0

// The meta type node as this function reads it: its type info first.
struct TypeNode_1408F5A30
{
    TypeInfo_1408F5A30 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1408F5A30
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408F5A30
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1408F5A30;
typedef const void* (*AnyVtable_1408F5A30)(int nOp, const Any_1408F5A30* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1408F5A30
{
    AnyVtable_1408F5A30 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1408F5A30* pNode;      // 0x20

    TypeInfo_1408F5A30 Type() const
    {
        TypeInfo_1408F5A30 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1408F5A30 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1408F5A30
{
    TypeInfo_1408F5A30 tInfo;
};
inline BaseNode_1408F5A30* FindBase_1408F5A30(const IsBase_1408F5A30& tPredicate, TypeNode_1408F5A30* pNode)
{
    return reinterpret_cast<BaseNode_1408F5A30*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1408F5A30*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x00000001408F5A30
const void* sub_00000001408F5A30(const Any_1408F5A30* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1408F5A30 tInfo = ((TypeNode_1408F5A30*)sub_00000001408E6CF0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1408F5A30 tStored = pAny->Type();
            return tStored == GetTypeInfo_1408F5A30() ? pAny->Data() : nullptr;
        }
        BaseNode_1408F5A30* pBase = FindBase_1408F5A30(IsBase_1408F5A30{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
