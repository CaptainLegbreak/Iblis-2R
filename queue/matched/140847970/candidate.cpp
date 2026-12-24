// EnTT meta: meta_any::try_cast for one type (the type behind 0x140819140). Written by contrib/families/anycast.py.
struct StringView_140847970
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140847970
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140847970 tName;     // 0x08
    TypeInfo_140847970() : nIndex(0), nId(0), tName() {}
    TypeInfo_140847970(unsigned int nIndexIn, unsigned int nIdIn, StringView_140847970 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140847970& other) const { return nId == other.nId; }
};
int sub_0000000140843F40();   // 0x0000000140843F40

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140847970 GetTypeInfo_140847970()
{
    const unsigned int nIndex = sub_0000000140843F40();
    const unsigned int nId = sub_0000000140843F40();
    return TypeInfo_140847970(nIndex, nId, StringView_140847970{});
}

struct TypeDesc_140819140;
const TypeDesc_140819140* sub_0000000140819140();   // 0x0000000140819140

// The meta type node as this function reads it: its type info first.
struct TypeNode_140847970
{
    TypeInfo_140847970 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140847970
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140847970
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140847970;
typedef const void* (*AnyVtable_140847970)(int nOp, const Any_140847970* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140847970
{
    AnyVtable_140847970 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140847970* pNode;      // 0x20

    TypeInfo_140847970 Type() const
    {
        TypeInfo_140847970 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140847970 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140847970
{
    TypeInfo_140847970 tInfo;
};
inline BaseNode_140847970* FindBase_140847970(const IsBase_140847970& tPredicate, TypeNode_140847970* pNode)
{
    return reinterpret_cast<BaseNode_140847970*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140847970*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140847970
const void* sub_0000000140847970(const Any_140847970* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140847970 tInfo = ((TypeNode_140847970*)sub_0000000140819140())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140847970 tStored = pAny->Type();
            return tStored == GetTypeInfo_140847970() ? pAny->Data() : nullptr;
        }
        BaseNode_140847970* pBase = FindBase_140847970(IsBase_140847970{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
