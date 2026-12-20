// EnTT meta: meta_any::try_cast for one type (the type behind 0x140629D90). Written by contrib/families/anycast.py.
struct StringView_14063CA50
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14063CA50
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063CA50 tName;     // 0x08
    TypeInfo_14063CA50() : nIndex(0), nId(0), tName() {}
    TypeInfo_14063CA50(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063CA50 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14063CA50& other) const { return nId == other.nId; }
};
int sub_00000001406383D0();   // 0x00000001406383D0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14063CA50 GetTypeInfo_14063CA50()
{
    const unsigned int nIndex = sub_00000001406383D0();
    const unsigned int nId = sub_00000001406383D0();
    return TypeInfo_14063CA50(nIndex, nId, StringView_14063CA50{});
}

struct Object_140629D90;
Object_140629D90* sub_0000000140629D90();   // 0x0000000140629D90

// The meta type node as this function reads it: its type info first.
struct TypeNode_14063CA50
{
    TypeInfo_14063CA50 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_14063CA50
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14063CA50
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14063CA50;
typedef const void* (*AnyVtable_14063CA50)(int nOp, const Any_14063CA50* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14063CA50
{
    AnyVtable_14063CA50 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14063CA50* pNode;      // 0x20

    TypeInfo_14063CA50 Type() const
    {
        TypeInfo_14063CA50 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14063CA50 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14063CA50
{
    TypeInfo_14063CA50 tInfo;
};
inline BaseNode_14063CA50* FindBase_14063CA50(const IsBase_14063CA50& tPredicate, TypeNode_14063CA50* pNode)
{
    return reinterpret_cast<BaseNode_14063CA50*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_14063CA50*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x000000014063CA50
const void* sub_000000014063CA50(const Any_14063CA50* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14063CA50 tInfo = ((TypeNode_14063CA50*)sub_0000000140629D90())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14063CA50 tStored = pAny->Type();
            return tStored == GetTypeInfo_14063CA50() ? pAny->Data() : nullptr;
        }
        BaseNode_14063CA50* pBase = FindBase_14063CA50(IsBase_14063CA50{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
