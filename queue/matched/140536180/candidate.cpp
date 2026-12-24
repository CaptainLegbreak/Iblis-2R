// EnTT meta: meta_any::try_cast for one type (the type behind 0x14050A330). Written by contrib/families/anycast.py.
struct StringView_140536180
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140536180
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140536180 tName;     // 0x08
    TypeInfo_140536180() : nIndex(0), nId(0), tName() {}
    TypeInfo_140536180(unsigned int nIndexIn, unsigned int nIdIn, StringView_140536180 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140536180& other) const { return nId == other.nId; }
};
int sub_000000014052B5E0();   // 0x000000014052B5E0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140536180 GetTypeInfo_140536180()
{
    const unsigned int nIndex = sub_000000014052B5E0();
    const unsigned int nId = sub_000000014052B5E0();
    return TypeInfo_140536180(nIndex, nId, StringView_140536180{});
}

struct Object_14050A330;
Object_14050A330* sub_000000014050A330();   // 0x000000014050A330

// The meta type node as this function reads it: its type info first.
struct TypeNode_140536180
{
    TypeInfo_140536180 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140536180
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140536180
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140536180;
typedef const void* (*AnyVtable_140536180)(int nOp, const Any_140536180* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140536180
{
    AnyVtable_140536180 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140536180* pNode;      // 0x20

    TypeInfo_140536180 Type() const
    {
        TypeInfo_140536180 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140536180 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140536180
{
    TypeInfo_140536180 tInfo;
};
inline BaseNode_140536180* FindBase_140536180(const IsBase_140536180& tPredicate, TypeNode_140536180* pNode)
{
    return reinterpret_cast<BaseNode_140536180*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140536180*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140536180
const void* sub_0000000140536180(const Any_140536180* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140536180 tInfo = ((TypeNode_140536180*)sub_000000014050A330())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140536180 tStored = pAny->Type();
            return tStored == GetTypeInfo_140536180() ? pAny->Data() : nullptr;
        }
        BaseNode_140536180* pBase = FindBase_140536180(IsBase_140536180{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
