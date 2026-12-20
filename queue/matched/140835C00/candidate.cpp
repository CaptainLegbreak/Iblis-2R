// EnTT meta: meta_any::try_cast for one type (the type behind 0x14082D2A0). Written by contrib/families/anycast.py.
struct StringView_140835C00
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140835C00
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140835C00 tName;     // 0x08
    TypeInfo_140835C00() : nIndex(0), nId(0), tName() {}
    TypeInfo_140835C00(unsigned int nIndexIn, unsigned int nIdIn, StringView_140835C00 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140835C00& other) const { return nId == other.nId; }
};
int sub_00000001406F9570();   // 0x00000001406F9570

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140835C00 GetTypeInfo_140835C00()
{
    const unsigned int nIndex = sub_00000001406F9570();
    const unsigned int nId = sub_00000001406F9570();
    return TypeInfo_140835C00(nIndex, nId, StringView_140835C00{});
}

struct Object_14082D2A0;
Object_14082D2A0* sub_000000014082D2A0();   // 0x000000014082D2A0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140835C00
{
    TypeInfo_140835C00 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_140835C00
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140835C00
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140835C00;
typedef const void* (*AnyVtable_140835C00)(int nOp, const Any_140835C00* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140835C00
{
    AnyVtable_140835C00 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140835C00* pNode;      // 0x20

    TypeInfo_140835C00 Type() const
    {
        TypeInfo_140835C00 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140835C00 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140835C00
{
    TypeInfo_140835C00 tInfo;
};
inline BaseNode_140835C00* FindBase_140835C00(const IsBase_140835C00& tPredicate, TypeNode_140835C00* pNode)
{
    return reinterpret_cast<BaseNode_140835C00*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_140835C00*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x0000000140835C00
const void* sub_0000000140835C00(const Any_140835C00* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140835C00 tInfo = ((TypeNode_140835C00*)sub_000000014082D2A0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140835C00 tStored = pAny->Type();
            return tStored == GetTypeInfo_140835C00() ? pAny->Data() : nullptr;
        }
        BaseNode_140835C00* pBase = FindBase_140835C00(IsBase_140835C00{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
