// EnTT meta: meta_any::try_cast for one type (the type behind 0x140629620). Written by contrib/families/anycast.py.
struct StringView_14063AAF0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14063AAF0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063AAF0 tName;     // 0x08
    TypeInfo_14063AAF0() : nIndex(0), nId(0), tName() {}
    TypeInfo_14063AAF0(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063AAF0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14063AAF0& other) const { return nId == other.nId; }
};
int sub_000000014061F030();   // 0x000000014061F030

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14063AAF0 GetTypeInfo_14063AAF0()
{
    const unsigned int nIndex = sub_000000014061F030();
    const unsigned int nId = sub_000000014061F030();
    return TypeInfo_14063AAF0(nIndex, nId, StringView_14063AAF0{});
}

struct Object_140629620;
Object_140629620* sub_0000000140629620();   // 0x0000000140629620

// The meta type node as this function reads it: its type info first.
struct TypeNode_14063AAF0
{
    TypeInfo_14063AAF0 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_14063AAF0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14063AAF0
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_14063AAF0;
typedef const void* (*AnyVtable_14063AAF0)(int nOp, const Any_14063AAF0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14063AAF0
{
    AnyVtable_14063AAF0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14063AAF0* pNode;      // 0x20

    TypeInfo_14063AAF0 Type() const
    {
        TypeInfo_14063AAF0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14063AAF0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14063AAF0
{
    TypeInfo_14063AAF0 tInfo;
};
inline BaseNode_14063AAF0* FindBase_14063AAF0(const IsBase_14063AAF0& tPredicate, TypeNode_14063AAF0* pNode)
{
    return reinterpret_cast<BaseNode_14063AAF0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_14063AAF0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x000000014063AAF0
const void* sub_000000014063AAF0(const Any_14063AAF0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14063AAF0 tInfo = ((TypeNode_14063AAF0*)sub_0000000140629620())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14063AAF0 tStored = pAny->Type();
            return tStored == GetTypeInfo_14063AAF0() ? pAny->Data() : nullptr;
        }
        BaseNode_14063AAF0* pBase = FindBase_14063AAF0(IsBase_14063AAF0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
