// EnTT meta: meta_any::try_cast for one type (the type behind 0x14050B540). Written by contrib/families/anycast.py.
struct StringView_14054DAF0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14054DAF0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14054DAF0 tName;     // 0x08
    TypeInfo_14054DAF0() : nIndex(0), nId(0), tName() {}
    TypeInfo_14054DAF0(unsigned int nIndexIn, unsigned int nIdIn, StringView_14054DAF0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14054DAF0& other) const { return nId == other.nId; }
};
int sub_000000014052B2E0();   // 0x000000014052B2E0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14054DAF0 GetTypeInfo_14054DAF0()
{
    const unsigned int nIndex = sub_000000014052B2E0();
    const unsigned int nId = sub_000000014052B2E0();
    return TypeInfo_14054DAF0(nIndex, nId, StringView_14054DAF0{});
}

struct Object_14050B540;
Object_14050B540* sub_000000014050B540();   // 0x000000014050B540

// The meta type node as this function reads it: its type info first.
struct TypeNode_14054DAF0
{
    TypeInfo_14054DAF0 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_14054DAF0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14054DAF0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14054DAF0;
typedef const void* (*AnyVtable_14054DAF0)(int nOp, const Any_14054DAF0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14054DAF0
{
    AnyVtable_14054DAF0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14054DAF0* pNode;      // 0x20

    TypeInfo_14054DAF0 Type() const
    {
        TypeInfo_14054DAF0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14054DAF0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14054DAF0
{
    TypeInfo_14054DAF0 tInfo;
};
inline BaseNode_14054DAF0* FindBase_14054DAF0(const IsBase_14054DAF0& tPredicate, TypeNode_14054DAF0* pNode)
{
    return reinterpret_cast<BaseNode_14054DAF0*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_14054DAF0*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x000000014054DAF0
const void* sub_000000014054DAF0(const Any_14054DAF0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14054DAF0 tInfo = ((TypeNode_14054DAF0*)sub_000000014050B540())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14054DAF0 tStored = pAny->Type();
            return tStored == GetTypeInfo_14054DAF0() ? pAny->Data() : nullptr;
        }
        BaseNode_14054DAF0* pBase = FindBase_14054DAF0(IsBase_14054DAF0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
