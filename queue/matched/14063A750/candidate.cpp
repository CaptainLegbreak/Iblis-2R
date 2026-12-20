// EnTT meta: meta_any::try_cast for one type (the type behind 0x140629840). Written by contrib/families/anycast.py.
struct StringView_14063A750
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14063A750
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063A750 tName;     // 0x08
    TypeInfo_14063A750() : nIndex(0), nId(0), tName() {}
    TypeInfo_14063A750(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063A750 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14063A750& other) const { return nId == other.nId; }
};
int sub_0000000140638490();   // 0x0000000140638490

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14063A750 GetTypeInfo_14063A750()
{
    const unsigned int nIndex = sub_0000000140638490();
    const unsigned int nId = sub_0000000140638490();
    return TypeInfo_14063A750(nIndex, nId, StringView_14063A750{});
}

struct Object_140629840;
Object_140629840* sub_0000000140629840();   // 0x0000000140629840

// The meta type node as this function reads it: its type info first.
struct TypeNode_14063A750
{
    TypeInfo_14063A750 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_14063A750
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14063A750
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14063A750;
typedef const void* (*AnyVtable_14063A750)(int nOp, const Any_14063A750* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14063A750
{
    AnyVtable_14063A750 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14063A750* pNode;      // 0x20

    TypeInfo_14063A750 Type() const
    {
        TypeInfo_14063A750 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14063A750 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14063A750
{
    TypeInfo_14063A750 tInfo;
};
inline BaseNode_14063A750* FindBase_14063A750(const IsBase_14063A750& tPredicate, TypeNode_14063A750* pNode)
{
    return reinterpret_cast<BaseNode_14063A750*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_14063A750*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x000000014063A750
const void* sub_000000014063A750(const Any_14063A750* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14063A750 tInfo = ((TypeNode_14063A750*)sub_0000000140629840())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14063A750 tStored = pAny->Type();
            return tStored == GetTypeInfo_14063A750() ? pAny->Data() : nullptr;
        }
        BaseNode_14063A750* pBase = FindBase_14063A750(IsBase_14063A750{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
