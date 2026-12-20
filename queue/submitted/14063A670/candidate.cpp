// EnTT meta: meta_any::try_cast for one type (the type behind 0x140629840). Written by contrib/families/anycast.py.
struct StringView_14063A670
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14063A670
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14063A670 tName;     // 0x08
    TypeInfo_14063A670() : nIndex(0), nId(0), tName() {}
    TypeInfo_14063A670(unsigned int nIndexIn, unsigned int nIdIn, StringView_14063A670 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14063A670& other) const { return nId == other.nId; }
};
int sub_0000000140638490();   // 0x0000000140638490

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14063A670 GetTypeInfo_14063A670()
{
    const unsigned int nIndex = sub_0000000140638490();
    const unsigned int nId = sub_0000000140638490();
    return TypeInfo_14063A670(nIndex, nId, StringView_14063A670{});
}

struct Object_140629840;
Object_140629840* sub_0000000140629840();   // 0x0000000140629840

// The meta type node as this function reads it: its type info first.
struct TypeNode_14063A670
{
    TypeInfo_14063A670 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_14063A670
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14063A670
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_14063A670;
typedef const void* (*AnyVtable_14063A670)(int nOp, const Any_14063A670* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14063A670
{
    AnyVtable_14063A670 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14063A670* pNode;      // 0x20

    TypeInfo_14063A670 Type() const
    {
        TypeInfo_14063A670 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14063A670 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14063A670
{
    TypeInfo_14063A670 tInfo;
};
inline BaseNode_14063A670* FindBase_14063A670(const IsBase_14063A670& tPredicate, TypeNode_14063A670* pNode)
{
    return reinterpret_cast<BaseNode_14063A670*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_14063A670*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x000000014063A670
const void* sub_000000014063A670(const Any_14063A670* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14063A670 tInfo = ((TypeNode_14063A670*)sub_0000000140629840())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14063A670 tStored = pAny->Type();
            return tStored == GetTypeInfo_14063A670() ? pAny->Data() : nullptr;
        }
        BaseNode_14063A670* pBase = FindBase_14063A670(IsBase_14063A670{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
