// EnTT meta: meta_any::try_cast for one type (the type behind 0x1408E7240). Written by contrib/families/anycast.py.
struct StringView_1408F5210
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408F5210
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408F5210 tName;     // 0x08
    TypeInfo_1408F5210() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408F5210(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408F5210 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1408F5210& other) const { return nId == other.nId; }
};
int sub_00000001408F42F0();   // 0x00000001408F42F0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1408F5210 GetTypeInfo_1408F5210()
{
    const unsigned int nIndex = sub_00000001408F42F0();
    const unsigned int nId = sub_00000001408F42F0();
    return TypeInfo_1408F5210(nIndex, nId, StringView_1408F5210{});
}

struct Object_1408E7240;
Object_1408E7240* sub_00000001408E7240();   // 0x00000001408E7240

// The meta type node as this function reads it: its type info first.
struct TypeNode_1408F5210
{
    TypeInfo_1408F5210 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1408F5210
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408F5210
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1408F5210;
typedef const void* (*AnyVtable_1408F5210)(int nOp, const Any_1408F5210* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1408F5210
{
    AnyVtable_1408F5210 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1408F5210* pNode;      // 0x20

    TypeInfo_1408F5210 Type() const
    {
        TypeInfo_1408F5210 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1408F5210 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1408F5210
{
    TypeInfo_1408F5210 tInfo;
};
inline BaseNode_1408F5210* FindBase_1408F5210(const IsBase_1408F5210& tPredicate, TypeNode_1408F5210* pNode)
{
    return reinterpret_cast<BaseNode_1408F5210*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1408F5210*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x00000001408F5210
const void* sub_00000001408F5210(const Any_1408F5210* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1408F5210 tInfo = ((TypeNode_1408F5210*)sub_00000001408E7240())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1408F5210 tStored = pAny->Type();
            return tStored == GetTypeInfo_1408F5210() ? pAny->Data() : nullptr;
        }
        BaseNode_1408F5210* pBase = FindBase_1408F5210(IsBase_1408F5210{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
