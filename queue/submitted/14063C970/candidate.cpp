// EnTT meta: meta_any::try_cast for one type (the type behind 0x140629FB0). Written by contrib/families/anycast.py.
struct StringView_14063C970
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14063C970
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063C970 tName;     // 0x08
    TypeInfo_14063C970() : nIndex(0), nId(0), tName() {}
    TypeInfo_14063C970(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063C970 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14063C970& other) const { return nId == other.nId; }
};
int sub_0000000140638310();   // 0x0000000140638310

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14063C970 GetTypeInfo_14063C970()
{
    const unsigned int nIndex = sub_0000000140638310();
    const unsigned int nId = sub_0000000140638310();
    return TypeInfo_14063C970(nIndex, nId, StringView_14063C970{});
}

struct Object_140629FB0;
Object_140629FB0* sub_0000000140629FB0();   // 0x0000000140629FB0

// The meta type node as this function reads it: its type info first.
struct TypeNode_14063C970
{
    TypeInfo_14063C970 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_14063C970
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14063C970
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14063C970;
typedef const void* (*AnyVtable_14063C970)(int nOp, const Any_14063C970* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14063C970
{
    AnyVtable_14063C970 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14063C970* pNode;      // 0x20

    TypeInfo_14063C970 Type() const
    {
        TypeInfo_14063C970 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14063C970 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14063C970
{
    TypeInfo_14063C970 tInfo;
};
inline BaseNode_14063C970* FindBase_14063C970(const IsBase_14063C970& tPredicate, TypeNode_14063C970* pNode)
{
    return reinterpret_cast<BaseNode_14063C970*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_14063C970*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x000000014063C970
const void* sub_000000014063C970(const Any_14063C970* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14063C970 tInfo = ((TypeNode_14063C970*)sub_0000000140629FB0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14063C970 tStored = pAny->Type();
            return tStored == GetTypeInfo_14063C970() ? pAny->Data() : nullptr;
        }
        BaseNode_14063C970* pBase = FindBase_14063C970(IsBase_14063C970{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
