// EnTT meta: meta_any::try_cast for one type (the type behind 0x14082CC40). Written by contrib/families/anycast.py.
struct StringView_140836350
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140836350
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140836350 tName;     // 0x08
    TypeInfo_140836350() : nIndex(0), nId(0), tName() {}
    TypeInfo_140836350(unsigned int nIndexIn, unsigned int nIdIn, StringView_140836350 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140836350& other) const { return nId == other.nId; }
};
int sub_0000000140706300();   // 0x0000000140706300

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140836350 GetTypeInfo_140836350()
{
    const unsigned int nIndex = sub_0000000140706300();
    const unsigned int nId = sub_0000000140706300();
    return TypeInfo_140836350(nIndex, nId, StringView_140836350{});
}

struct Descriptor_14082CC40;
Descriptor_14082CC40* sub_000000014082CC40();   // 0x000000014082CC40

// The meta type node as this function reads it: its type info first.
struct TypeNode_140836350
{
    TypeInfo_140836350 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_140836350
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140836350
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140836350;
typedef const void* (*AnyVtable_140836350)(int nOp, const Any_140836350* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140836350
{
    AnyVtable_140836350 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140836350* pNode;      // 0x20

    TypeInfo_140836350 Type() const
    {
        TypeInfo_140836350 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140836350 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140836350
{
    TypeInfo_140836350 tInfo;
};
inline BaseNode_140836350* FindBase_140836350(const IsBase_140836350& tPredicate, TypeNode_140836350* pNode)
{
    return reinterpret_cast<BaseNode_140836350*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_140836350*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x0000000140836350
const void* sub_0000000140836350(const Any_140836350* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140836350 tInfo = ((TypeNode_140836350*)sub_000000014082CC40())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140836350 tStored = pAny->Type();
            return tStored == GetTypeInfo_140836350() ? pAny->Data() : nullptr;
        }
        BaseNode_140836350* pBase = FindBase_140836350(IsBase_140836350{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
