// EnTT meta: meta_any::try_cast for one type (the type behind 0x140629500). Written by contrib/families/anycast.py.
struct StringView_14063CB30
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14063CB30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063CB30 tName;     // 0x08
    TypeInfo_14063CB30() : nIndex(0), nId(0), tName() {}
    TypeInfo_14063CB30(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063CB30 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14063CB30& other) const { return nId == other.nId; }
};
int sub_00000001406384F0();   // 0x00000001406384F0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14063CB30 GetTypeInfo_14063CB30()
{
    const unsigned int nIndex = sub_00000001406384F0();
    const unsigned int nId = sub_00000001406384F0();
    return TypeInfo_14063CB30(nIndex, nId, StringView_14063CB30{});
}

struct Object_140629500;
Object_140629500* sub_0000000140629500();   // 0x0000000140629500

// The meta type node as this function reads it: its type info first.
struct TypeNode_14063CB30
{
    TypeInfo_14063CB30 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_14063CB30
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14063CB30
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14063CB30;
typedef const void* (*AnyVtable_14063CB30)(int nOp, const Any_14063CB30* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14063CB30
{
    AnyVtable_14063CB30 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14063CB30* pNode;      // 0x20

    TypeInfo_14063CB30 Type() const
    {
        TypeInfo_14063CB30 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14063CB30 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14063CB30
{
    TypeInfo_14063CB30 tInfo;
};
inline BaseNode_14063CB30* FindBase_14063CB30(const IsBase_14063CB30& tPredicate, TypeNode_14063CB30* pNode)
{
    return reinterpret_cast<BaseNode_14063CB30*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_14063CB30*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x000000014063CB30
const void* sub_000000014063CB30(const Any_14063CB30* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14063CB30 tInfo = ((TypeNode_14063CB30*)sub_0000000140629500())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14063CB30 tStored = pAny->Type();
            return tStored == GetTypeInfo_14063CB30() ? pAny->Data() : nullptr;
        }
        BaseNode_14063CB30* pBase = FindBase_14063CB30(IsBase_14063CB30{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
