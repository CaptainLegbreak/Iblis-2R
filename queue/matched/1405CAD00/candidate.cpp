// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405B9ED0). Written by contrib/families/anycast.py.
struct StringView_1405CAD00
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405CAD00
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405CAD00 tName;     // 0x08
    TypeInfo_1405CAD00() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405CAD00(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405CAD00 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405CAD00& other) const { return nId == other.nId; }
};
int sub_00000001405C8B20();   // 0x00000001405C8B20

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405CAD00 GetTypeInfo_1405CAD00()
{
    const unsigned int nIndex = sub_00000001405C8B20();
    const unsigned int nId = sub_00000001405C8B20();
    return TypeInfo_1405CAD00(nIndex, nId, StringView_1405CAD00{});
}

struct Object_1405B9ED0;
Object_1405B9ED0* sub_00000001405B9ED0();   // 0x00000001405B9ED0

// The meta type node as this function reads it: its type info first.
struct TypeNode_1405CAD00
{
    TypeInfo_1405CAD00 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_1405CAD00
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405CAD00
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1405CAD00;
typedef const void* (*AnyVtable_1405CAD00)(int nOp, const Any_1405CAD00* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1405CAD00
{
    AnyVtable_1405CAD00 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1405CAD00* pNode;      // 0x20

    TypeInfo_1405CAD00 Type() const
    {
        TypeInfo_1405CAD00 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1405CAD00 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1405CAD00
{
    TypeInfo_1405CAD00 tInfo;
};
inline BaseNode_1405CAD00* FindBase_1405CAD00(const IsBase_1405CAD00& tPredicate, TypeNode_1405CAD00* pNode)
{
    return reinterpret_cast<BaseNode_1405CAD00*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_1405CAD00*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x00000001405CAD00
const void* sub_00000001405CAD00(const Any_1405CAD00* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1405CAD00 tInfo = ((TypeNode_1405CAD00*)sub_00000001405B9ED0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1405CAD00 tStored = pAny->Type();
            return tStored == GetTypeInfo_1405CAD00() ? pAny->Data() : nullptr;
        }
        BaseNode_1405CAD00* pBase = FindBase_1405CAD00(IsBase_1405CAD00{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
