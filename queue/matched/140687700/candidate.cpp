// EnTT meta: meta_any::try_cast for one type (the type behind 0x140677A10). Written by contrib/families/anycast.py.
struct StringView_140687700
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140687700
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140687700 tName;     // 0x08
    TypeInfo_140687700() : nIndex(0), nId(0), tName() {}
    TypeInfo_140687700(unsigned int nIndexIn, unsigned int nIdIn, StringView_140687700 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140687700& other) const { return nId == other.nId; }
};
int sub_000000014052D920();   // 0x000000014052D920

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140687700 GetTypeInfo_140687700()
{
    const unsigned int nIndex = sub_000000014052D920();
    const unsigned int nId = sub_000000014052D920();
    return TypeInfo_140687700(nIndex, nId, StringView_140687700{});
}

struct Object_140677A10;
Object_140677A10* sub_0000000140677A10();   // 0x0000000140677A10

// The meta type node as this function reads it: its type info first.
struct TypeNode_140687700
{
    TypeInfo_140687700 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140687700
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140687700
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140687700;
typedef const void* (*AnyVtable_140687700)(int nOp, const Any_140687700* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140687700
{
    AnyVtable_140687700 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140687700* pNode;      // 0x20

    TypeInfo_140687700 Type() const
    {
        TypeInfo_140687700 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140687700 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140687700
{
    TypeInfo_140687700 tInfo;
};
inline BaseNode_140687700* FindBase_140687700(const IsBase_140687700& tPredicate, TypeNode_140687700* pNode)
{
    return reinterpret_cast<BaseNode_140687700*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140687700*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140687700
const void* sub_0000000140687700(const Any_140687700* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140687700 tInfo = ((TypeNode_140687700*)sub_0000000140677A10())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140687700 tStored = pAny->Type();
            return tStored == GetTypeInfo_140687700() ? pAny->Data() : nullptr;
        }
        BaseNode_140687700* pBase = FindBase_140687700(IsBase_140687700{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
