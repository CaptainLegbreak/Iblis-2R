// EnTT meta: meta_any::try_cast for one type (the type behind 0x1406293E0). Written by contrib/families/anycast.py.
struct StringView_14063CC10
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14063CC10
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063CC10 tName;     // 0x08
    TypeInfo_14063CC10() : nIndex(0), nId(0), tName() {}
    TypeInfo_14063CC10(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063CC10 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14063CC10& other) const { return nId == other.nId; }
};
int sub_0000000140638550();   // 0x0000000140638550

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14063CC10 GetTypeInfo_14063CC10()
{
    const unsigned int nIndex = sub_0000000140638550();
    const unsigned int nId = sub_0000000140638550();
    return TypeInfo_14063CC10(nIndex, nId, StringView_14063CC10{});
}

struct Object_1406293E0;
Object_1406293E0* sub_00000001406293E0();   // 0x00000001406293E0

// The meta type node as this function reads it: its type info first.
struct TypeNode_14063CC10
{
    TypeInfo_14063CC10 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_14063CC10
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14063CC10
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14063CC10;
typedef const void* (*AnyVtable_14063CC10)(int nOp, const Any_14063CC10* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14063CC10
{
    AnyVtable_14063CC10 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14063CC10* pNode;      // 0x20

    TypeInfo_14063CC10 Type() const
    {
        TypeInfo_14063CC10 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14063CC10 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14063CC10
{
    TypeInfo_14063CC10 tInfo;
};
inline BaseNode_14063CC10* FindBase_14063CC10(const IsBase_14063CC10& tPredicate, TypeNode_14063CC10* pNode)
{
    return reinterpret_cast<BaseNode_14063CC10*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_14063CC10*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x000000014063CC10
const void* sub_000000014063CC10(const Any_14063CC10* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14063CC10 tInfo = ((TypeNode_14063CC10*)sub_00000001406293E0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14063CC10 tStored = pAny->Type();
            return tStored == GetTypeInfo_14063CC10() ? pAny->Data() : nullptr;
        }
        BaseNode_14063CC10* pBase = FindBase_14063CC10(IsBase_14063CC10{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
