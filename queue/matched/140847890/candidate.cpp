// EnTT meta: meta_any::try_cast for one type (the type behind 0x140819140). Written by contrib/families/anycast.py.
struct StringView_140847890
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140847890
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140847890 tName;     // 0x08
    TypeInfo_140847890() : nIndex(0), nId(0), tName() {}
    TypeInfo_140847890(unsigned int nIndexIn, unsigned int nIdIn, StringView_140847890 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140847890& other) const { return nId == other.nId; }
};
int sub_0000000140843F40();   // 0x0000000140843F40

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140847890 GetTypeInfo_140847890()
{
    const unsigned int nIndex = sub_0000000140843F40();
    const unsigned int nId = sub_0000000140843F40();
    return TypeInfo_140847890(nIndex, nId, StringView_140847890{});
}

struct TypeDesc_140819140;
const TypeDesc_140819140* sub_0000000140819140();   // 0x0000000140819140

// The meta type node as this function reads it: its type info first.
struct TypeNode_140847890
{
    TypeInfo_140847890 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140847890
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140847890
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140847890;
typedef const void* (*AnyVtable_140847890)(int nOp, const Any_140847890* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140847890
{
    AnyVtable_140847890 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140847890* pNode;      // 0x20

    TypeInfo_140847890 Type() const
    {
        TypeInfo_140847890 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140847890 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140847890
{
    TypeInfo_140847890 tInfo;
};
inline BaseNode_140847890* FindBase_140847890(const IsBase_140847890& tPredicate, TypeNode_140847890* pNode)
{
    return reinterpret_cast<BaseNode_140847890*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140847890*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140847890
const void* sub_0000000140847890(const Any_140847890* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140847890 tInfo = ((TypeNode_140847890*)sub_0000000140819140())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140847890 tStored = pAny->Type();
            return tStored == GetTypeInfo_140847890() ? pAny->Data() : nullptr;
        }
        BaseNode_140847890* pBase = FindBase_140847890(IsBase_140847890{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
