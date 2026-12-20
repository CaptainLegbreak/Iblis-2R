// EnTT meta: meta_any::try_cast for one type (the type behind 0x14082CE60). Written by contrib/families/anycast.py.
struct StringView_140835F80
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140835F80
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140835F80 tName;     // 0x08
    TypeInfo_140835F80() : nIndex(0), nId(0), tName() {}
    TypeInfo_140835F80(unsigned int nIndexIn, unsigned int nIdIn, StringView_140835F80 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140835F80& other) const { return nId == other.nId; }
};
int sub_0000000140835060();   // 0x0000000140835060

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140835F80 GetTypeInfo_140835F80()
{
    const unsigned int nIndex = sub_0000000140835060();
    const unsigned int nId = sub_0000000140835060();
    return TypeInfo_140835F80(nIndex, nId, StringView_140835F80{});
}

struct Descriptor_14082CE60;
Descriptor_14082CE60* sub_000000014082CE60();   // 0x000000014082CE60

// The meta type node as this function reads it: its type info first.
struct TypeNode_140835F80
{
    TypeInfo_140835F80 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_140835F80
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140835F80
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140835F80;
typedef const void* (*AnyVtable_140835F80)(int nOp, const Any_140835F80* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140835F80
{
    AnyVtable_140835F80 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140835F80* pNode;      // 0x20

    TypeInfo_140835F80 Type() const
    {
        TypeInfo_140835F80 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140835F80 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140835F80
{
    TypeInfo_140835F80 tInfo;
};
inline BaseNode_140835F80* FindBase_140835F80(const IsBase_140835F80& tPredicate, TypeNode_140835F80* pNode)
{
    return reinterpret_cast<BaseNode_140835F80*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_140835F80*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x0000000140835F80
const void* sub_0000000140835F80(const Any_140835F80* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140835F80 tInfo = ((TypeNode_140835F80*)sub_000000014082CE60())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140835F80 tStored = pAny->Type();
            return tStored == GetTypeInfo_140835F80() ? pAny->Data() : nullptr;
        }
        BaseNode_140835F80* pBase = FindBase_140835F80(IsBase_140835F80{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
