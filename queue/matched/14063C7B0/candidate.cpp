// EnTT meta: meta_any::try_cast for one type (the type behind 0x14062A830). Written by contrib/families/anycast.py.
struct StringView_14063C7B0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14063C7B0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063C7B0 tName;     // 0x08
    TypeInfo_14063C7B0() : nIndex(0), nId(0), tName() {}
    TypeInfo_14063C7B0(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063C7B0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14063C7B0& other) const { return nId == other.nId; }
};
int sub_00000001406380D0();   // 0x00000001406380D0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14063C7B0 GetTypeInfo_14063C7B0()
{
    const unsigned int nIndex = sub_00000001406380D0();
    const unsigned int nId = sub_00000001406380D0();
    return TypeInfo_14063C7B0(nIndex, nId, StringView_14063C7B0{});
}

struct Object_14062A830;
Object_14062A830* sub_000000014062A830();   // 0x000000014062A830

// The meta type node as this function reads it: its type info first.
struct TypeNode_14063C7B0
{
    TypeInfo_14063C7B0 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_14063C7B0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14063C7B0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14063C7B0;
typedef const void* (*AnyVtable_14063C7B0)(int nOp, const Any_14063C7B0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14063C7B0
{
    AnyVtable_14063C7B0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14063C7B0* pNode;      // 0x20

    TypeInfo_14063C7B0 Type() const
    {
        TypeInfo_14063C7B0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14063C7B0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14063C7B0
{
    TypeInfo_14063C7B0 tInfo;
};
inline BaseNode_14063C7B0* FindBase_14063C7B0(const IsBase_14063C7B0& tPredicate, TypeNode_14063C7B0* pNode)
{
    return reinterpret_cast<BaseNode_14063C7B0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_14063C7B0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x000000014063C7B0
const void* sub_000000014063C7B0(const Any_14063C7B0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14063C7B0 tInfo = ((TypeNode_14063C7B0*)sub_000000014062A830())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14063C7B0 tStored = pAny->Type();
            return tStored == GetTypeInfo_14063C7B0() ? pAny->Data() : nullptr;
        }
        BaseNode_14063C7B0* pBase = FindBase_14063C7B0(IsBase_14063C7B0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
