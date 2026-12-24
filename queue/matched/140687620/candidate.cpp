// EnTT meta: meta_any::try_cast for one type (the type behind 0x140677B20). Written by contrib/families/anycast.py.
struct StringView_140687620
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140687620
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140687620 tName;     // 0x08
    TypeInfo_140687620() : nIndex(0), nId(0), tName() {}
    TypeInfo_140687620(unsigned int nIndexIn, unsigned int nIdIn, StringView_140687620 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140687620& other) const { return nId == other.nId; }
};
int sub_0000000140685C30();   // 0x0000000140685C30

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140687620 GetTypeInfo_140687620()
{
    const unsigned int nIndex = sub_0000000140685C30();
    const unsigned int nId = sub_0000000140685C30();
    return TypeInfo_140687620(nIndex, nId, StringView_140687620{});
}

struct Object_140677B20;
Object_140677B20* sub_0000000140677B20();   // 0x0000000140677B20

// The meta type node as this function reads it: its type info first.
struct TypeNode_140687620
{
    TypeInfo_140687620 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140687620
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140687620
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140687620;
typedef const void* (*AnyVtable_140687620)(int nOp, const Any_140687620* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140687620
{
    AnyVtable_140687620 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140687620* pNode;      // 0x20

    TypeInfo_140687620 Type() const
    {
        TypeInfo_140687620 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140687620 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140687620
{
    TypeInfo_140687620 tInfo;
};
inline BaseNode_140687620* FindBase_140687620(const IsBase_140687620& tPredicate, TypeNode_140687620* pNode)
{
    return reinterpret_cast<BaseNode_140687620*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140687620*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140687620
const void* sub_0000000140687620(const Any_140687620* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140687620 tInfo = ((TypeNode_140687620*)sub_0000000140677B20())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140687620 tStored = pAny->Type();
            return tStored == GetTypeInfo_140687620() ? pAny->Data() : nullptr;
        }
        BaseNode_140687620* pBase = FindBase_140687620(IsBase_140687620{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
