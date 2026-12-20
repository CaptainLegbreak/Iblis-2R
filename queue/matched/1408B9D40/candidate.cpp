// EnTT meta: meta_any::try_cast for one type (the type behind 0x140889E90). Written by contrib/families/anycast.py.
struct StringView_1408B9D40
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408B9D40
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408B9D40 tName;     // 0x08
    TypeInfo_1408B9D40() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408B9D40(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408B9D40 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1408B9D40& other) const { return nId == other.nId; }
};
int sub_00000001408B5460();   // 0x00000001408B5460

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1408B9D40 GetTypeInfo_1408B9D40()
{
    const unsigned int nIndex = sub_00000001408B5460();
    const unsigned int nId = sub_00000001408B5460();
    return TypeInfo_1408B9D40(nIndex, nId, StringView_1408B9D40{});
}

struct Descriptor_140889E90;
Descriptor_140889E90* sub_0000000140889E90();   // 0x0000000140889E90

// The meta type node as this function reads it: its type info first.
struct TypeNode_1408B9D40
{
    TypeInfo_1408B9D40 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1408B9D40
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408B9D40
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1408B9D40;
typedef const void* (*AnyVtable_1408B9D40)(int nOp, const Any_1408B9D40* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1408B9D40
{
    AnyVtable_1408B9D40 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1408B9D40* pNode;      // 0x20

    TypeInfo_1408B9D40 Type() const
    {
        TypeInfo_1408B9D40 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1408B9D40 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1408B9D40
{
    TypeInfo_1408B9D40 tInfo;
};
inline BaseNode_1408B9D40* FindBase_1408B9D40(const IsBase_1408B9D40& tPredicate, TypeNode_1408B9D40* pNode)
{
    return reinterpret_cast<BaseNode_1408B9D40*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1408B9D40*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001408B9D40
const void* sub_00000001408B9D40(const Any_1408B9D40* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1408B9D40 tInfo = ((TypeNode_1408B9D40*)sub_0000000140889E90())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1408B9D40 tStored = pAny->Type();
            return tStored == GetTypeInfo_1408B9D40() ? pAny->Data() : nullptr;
        }
        BaseNode_1408B9D40* pBase = FindBase_1408B9D40(IsBase_1408B9D40{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
