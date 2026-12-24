// EnTT meta: meta_any::try_cast for one type (the type behind 0x14050AFF0). Written by contrib/families/anycast.py.
struct StringView_140535AA0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140535AA0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140535AA0 tName;     // 0x08
    TypeInfo_140535AA0() : nIndex(0), nId(0), tName() {}
    TypeInfo_140535AA0(unsigned int nIndexIn, unsigned int nIdIn, StringView_140535AA0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140535AA0& other) const { return nId == other.nId; }
};
int sub_000000014052CB00();   // 0x000000014052CB00

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140535AA0 GetTypeInfo_140535AA0()
{
    const unsigned int nIndex = sub_000000014052CB00();
    const unsigned int nId = sub_000000014052CB00();
    return TypeInfo_140535AA0(nIndex, nId, StringView_140535AA0{});
}

struct Object_14050AFF0;
Object_14050AFF0* sub_000000014050AFF0();   // 0x000000014050AFF0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140535AA0
{
    TypeInfo_140535AA0 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140535AA0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140535AA0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140535AA0;
typedef const void* (*AnyVtable_140535AA0)(int nOp, const Any_140535AA0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140535AA0
{
    AnyVtable_140535AA0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140535AA0* pNode;      // 0x20

    TypeInfo_140535AA0 Type() const
    {
        TypeInfo_140535AA0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140535AA0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140535AA0
{
    TypeInfo_140535AA0 tInfo;
};
inline BaseNode_140535AA0* FindBase_140535AA0(const IsBase_140535AA0& tPredicate, TypeNode_140535AA0* pNode)
{
    return reinterpret_cast<BaseNode_140535AA0*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140535AA0*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140535AA0
const void* sub_0000000140535AA0(const Any_140535AA0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140535AA0 tInfo = ((TypeNode_140535AA0*)sub_000000014050AFF0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140535AA0 tStored = pAny->Type();
            return tStored == GetTypeInfo_140535AA0() ? pAny->Data() : nullptr;
        }
        BaseNode_140535AA0* pBase = FindBase_140535AA0(IsBase_140535AA0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
