// EnTT meta: meta_any::try_cast for one type (the type behind 0x140578B20). Written by contrib/families/anycast.py.
struct StringView_1405A4E80
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405A4E80
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405A4E80 tName;     // 0x08
    TypeInfo_1405A4E80() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405A4E80(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405A4E80 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405A4E80& other) const { return nId == other.nId; }
};
int sub_000000014059B8F0();   // 0x000000014059B8F0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405A4E80 GetTypeInfo_1405A4E80()
{
    const unsigned int nIndex = sub_000000014059B8F0();
    const unsigned int nId = sub_000000014059B8F0();
    return TypeInfo_1405A4E80(nIndex, nId, StringView_1405A4E80{});
}

struct Object_140578B20;
Object_140578B20* sub_0000000140578B20();   // 0x0000000140578B20

// The meta type node as this function reads it: its type info first.
struct TypeNode_1405A4E80
{
    TypeInfo_1405A4E80 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1405A4E80
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405A4E80
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1405A4E80;
typedef const void* (*AnyVtable_1405A4E80)(int nOp, const Any_1405A4E80* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1405A4E80
{
    AnyVtable_1405A4E80 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1405A4E80* pNode;      // 0x20

    TypeInfo_1405A4E80 Type() const
    {
        TypeInfo_1405A4E80 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1405A4E80 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1405A4E80
{
    TypeInfo_1405A4E80 tInfo;
};
inline BaseNode_1405A4E80* FindBase_1405A4E80(const IsBase_1405A4E80& tPredicate, TypeNode_1405A4E80* pNode)
{
    return reinterpret_cast<BaseNode_1405A4E80*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1405A4E80*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001405A4E80
const void* sub_00000001405A4E80(const Any_1405A4E80* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1405A4E80 tInfo = ((TypeNode_1405A4E80*)sub_0000000140578B20())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1405A4E80 tStored = pAny->Type();
            return tStored == GetTypeInfo_1405A4E80() ? pAny->Data() : nullptr;
        }
        BaseNode_1405A4E80* pBase = FindBase_1405A4E80(IsBase_1405A4E80{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
