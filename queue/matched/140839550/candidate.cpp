// EnTT meta: meta_any::try_cast for one type (the type behind 0x14082CB30). Written by contrib/families/anycast.py.
struct StringView_140839550
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140839550
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140839550 tName;     // 0x08
    TypeInfo_140839550() : nIndex(0), nId(0), tName() {}
    TypeInfo_140839550(unsigned int nIndexIn, unsigned int nIdIn, StringView_140839550 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140839550& other) const { return nId == other.nId; }
};
int sub_00000001408350C0();   // 0x00000001408350C0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140839550 GetTypeInfo_140839550()
{
    const unsigned int nIndex = sub_00000001408350C0();
    const unsigned int nId = sub_00000001408350C0();
    return TypeInfo_140839550(nIndex, nId, StringView_140839550{});
}

struct Object_14082CB30;
Object_14082CB30* sub_000000014082CB30();   // 0x000000014082CB30

// The meta type node as this function reads it: its type info first.
struct TypeNode_140839550
{
    TypeInfo_140839550 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_140839550
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140839550
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140839550;
typedef const void* (*AnyVtable_140839550)(int nOp, const Any_140839550* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140839550
{
    AnyVtable_140839550 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140839550* pNode;      // 0x20

    TypeInfo_140839550 Type() const
    {
        TypeInfo_140839550 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140839550 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140839550
{
    TypeInfo_140839550 tInfo;
};
inline BaseNode_140839550* FindBase_140839550(const IsBase_140839550& tPredicate, TypeNode_140839550* pNode)
{
    return reinterpret_cast<BaseNode_140839550*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_140839550*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x0000000140839550
const void* sub_0000000140839550(const Any_140839550* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140839550 tInfo = ((TypeNode_140839550*)sub_000000014082CB30())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140839550 tStored = pAny->Type();
            return tStored == GetTypeInfo_140839550() ? pAny->Data() : nullptr;
        }
        BaseNode_140839550* pBase = FindBase_140839550(IsBase_140839550{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
