// EnTT meta: meta_any::try_cast for one type (the type behind 0x14050ADD0). Written by contrib/families/anycast.py.
struct StringView_140686C10
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140686C10
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140686C10 tName;     // 0x08
    TypeInfo_140686C10() : nIndex(0), nId(0), tName() {}
    TypeInfo_140686C10(unsigned int nIndexIn, unsigned int nIdIn, StringView_140686C10 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140686C10& other) const { return nId == other.nId; }
};
int sub_000000014052B4C0();   // 0x000000014052B4C0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140686C10 GetTypeInfo_140686C10()
{
    const unsigned int nIndex = sub_000000014052B4C0();
    const unsigned int nId = sub_000000014052B4C0();
    return TypeInfo_140686C10(nIndex, nId, StringView_140686C10{});
}

struct Object_14050ADD0;
Object_14050ADD0* sub_000000014050ADD0();   // 0x000000014050ADD0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140686C10
{
    TypeInfo_140686C10 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140686C10
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140686C10
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140686C10;
typedef const void* (*AnyVtable_140686C10)(int nOp, const Any_140686C10* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140686C10
{
    AnyVtable_140686C10 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140686C10* pNode;      // 0x20

    TypeInfo_140686C10 Type() const
    {
        TypeInfo_140686C10 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140686C10 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140686C10
{
    TypeInfo_140686C10 tInfo;
};
inline BaseNode_140686C10* FindBase_140686C10(const IsBase_140686C10& tPredicate, TypeNode_140686C10* pNode)
{
    return reinterpret_cast<BaseNode_140686C10*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140686C10*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140686C10
const void* sub_0000000140686C10(const Any_140686C10* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140686C10 tInfo = ((TypeNode_140686C10*)sub_000000014050ADD0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140686C10 tStored = pAny->Type();
            return tStored == GetTypeInfo_140686C10() ? pAny->Data() : nullptr;
        }
        BaseNode_140686C10* pBase = FindBase_140686C10(IsBase_140686C10{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
