// EnTT meta: meta_any::try_cast for one type (the type behind 0x14063DF40). Written by contrib/families/anycast.py.
struct StringView_140836510
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140836510
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140836510 tName;     // 0x08
    TypeInfo_140836510() : nIndex(0), nId(0), tName() {}
    TypeInfo_140836510(unsigned int nIndexIn, unsigned int nIdIn, StringView_140836510 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140836510& other) const { return nId == other.nId; }
};
int sub_000000014053D2C0();   // 0x000000014053D2C0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140836510 GetTypeInfo_140836510()
{
    const unsigned int nIndex = sub_000000014053D2C0();
    const unsigned int nId = sub_000000014053D2C0();
    return TypeInfo_140836510(nIndex, nId, StringView_140836510{});
}

struct Object_14063DF40;
Object_14063DF40* sub_000000014063DF40();   // 0x000000014063DF40

// The meta type node as this function reads it: its type info first.
struct TypeNode_140836510
{
    TypeInfo_140836510 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_140836510
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140836510
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140836510;
typedef const void* (*AnyVtable_140836510)(int nOp, const Any_140836510* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140836510
{
    AnyVtable_140836510 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140836510* pNode;      // 0x20

    TypeInfo_140836510 Type() const
    {
        TypeInfo_140836510 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140836510 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140836510
{
    TypeInfo_140836510 tInfo;
};
inline BaseNode_140836510* FindBase_140836510(const IsBase_140836510& tPredicate, TypeNode_140836510* pNode)
{
    return reinterpret_cast<BaseNode_140836510*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_140836510*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x0000000140836510
const void* sub_0000000140836510(const Any_140836510* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140836510 tInfo = ((TypeNode_140836510*)sub_000000014063DF40())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140836510 tStored = pAny->Type();
            return tStored == GetTypeInfo_140836510() ? pAny->Data() : nullptr;
        }
        BaseNode_140836510* pBase = FindBase_140836510(IsBase_140836510{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
