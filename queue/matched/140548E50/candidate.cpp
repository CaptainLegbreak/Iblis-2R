// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405451D0). Written by contrib/families/anycast.py.
struct StringView_140548E50
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140548E50
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548E50 tName;     // 0x08
    TypeInfo_140548E50() : nIndex(0), nId(0), tName() {}
    TypeInfo_140548E50(unsigned int nIndexIn, unsigned int nIdIn, StringView_140548E50 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140548E50& other) const { return nId == other.nId; }
};
int sub_0000000140548360();   // 0x0000000140548360

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140548E50 GetTypeInfo_140548E50()
{
    const unsigned int nIndex = sub_0000000140548360();
    const unsigned int nId = sub_0000000140548360();
    return TypeInfo_140548E50(nIndex, nId, StringView_140548E50{});
}

struct Object_1405451D0;
Object_1405451D0* sub_00000001405451D0();   // 0x00000001405451D0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140548E50
{
    TypeInfo_140548E50 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_140548E50
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140548E50
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140548E50;
typedef const void* (*AnyVtable_140548E50)(int nOp, const Any_140548E50* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140548E50
{
    AnyVtable_140548E50 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140548E50* pNode;      // 0x20

    TypeInfo_140548E50 Type() const
    {
        TypeInfo_140548E50 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140548E50 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140548E50
{
    TypeInfo_140548E50 tInfo;
};
inline BaseNode_140548E50* FindBase_140548E50(const IsBase_140548E50& tPredicate, TypeNode_140548E50* pNode)
{
    return reinterpret_cast<BaseNode_140548E50*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_140548E50*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x0000000140548E50
const void* sub_0000000140548E50(const Any_140548E50* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140548E50 tInfo = ((TypeNode_140548E50*)sub_00000001405451D0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140548E50 tStored = pAny->Type();
            return tStored == GetTypeInfo_140548E50() ? pAny->Data() : nullptr;
        }
        BaseNode_140548E50* pBase = FindBase_140548E50(IsBase_140548E50{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
