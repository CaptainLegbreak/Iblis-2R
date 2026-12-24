// EnTT meta: meta_any::try_cast for one type (the type behind 0x140677C30). Written by contrib/families/anycast.py.
struct StringView_140687150
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140687150
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140687150 tName;     // 0x08
    TypeInfo_140687150() : nIndex(0), nId(0), tName() {}
    TypeInfo_140687150(unsigned int nIndexIn, unsigned int nIdIn, StringView_140687150 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140687150& other) const { return nId == other.nId; }
};
int sub_0000000140685BD0();   // 0x0000000140685BD0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140687150 GetTypeInfo_140687150()
{
    const unsigned int nIndex = sub_0000000140685BD0();
    const unsigned int nId = sub_0000000140685BD0();
    return TypeInfo_140687150(nIndex, nId, StringView_140687150{});
}

struct Descriptor_140677C30;
Descriptor_140677C30* sub_0000000140677C30();   // 0x0000000140677C30

// The meta type node as this function reads it: its type info first.
struct TypeNode_140687150
{
    TypeInfo_140687150 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140687150
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140687150
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140687150;
typedef const void* (*AnyVtable_140687150)(int nOp, const Any_140687150* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140687150
{
    AnyVtable_140687150 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140687150* pNode;      // 0x20

    TypeInfo_140687150 Type() const
    {
        TypeInfo_140687150 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140687150 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140687150
{
    TypeInfo_140687150 tInfo;
};
inline BaseNode_140687150* FindBase_140687150(const IsBase_140687150& tPredicate, TypeNode_140687150* pNode)
{
    return reinterpret_cast<BaseNode_140687150*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140687150*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140687150
const void* sub_0000000140687150(const Any_140687150* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140687150 tInfo = ((TypeNode_140687150*)sub_0000000140677C30())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140687150 tStored = pAny->Type();
            return tStored == GetTypeInfo_140687150() ? pAny->Data() : nullptr;
        }
        BaseNode_140687150* pBase = FindBase_140687150(IsBase_140687150{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
