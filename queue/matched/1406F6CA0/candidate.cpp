// EnTT meta: meta_any::try_cast for one type (the type behind 0x1406E7860). Written by contrib/families/anycast.py.
struct StringView_1406F6CA0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1406F6CA0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406F6CA0 tName;     // 0x08
    TypeInfo_1406F6CA0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1406F6CA0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1406F6CA0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1406F6CA0& other) const { return nId == other.nId; }
};
int sub_00000001406F5800();   // 0x00000001406F5800

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1406F6CA0 GetTypeInfo_1406F6CA0()
{
    const unsigned int nIndex = sub_00000001406F5800();
    const unsigned int nId = sub_00000001406F5800();
    return TypeInfo_1406F6CA0(nIndex, nId, StringView_1406F6CA0{});
}

struct Descriptor_1406E7860;
Descriptor_1406E7860* sub_00000001406E7860();   // 0x00000001406E7860

// The meta type node as this function reads it: its type info first.
struct TypeNode_1406F6CA0
{
    TypeInfo_1406F6CA0 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_1406F6CA0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1406F6CA0
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1406F6CA0;
typedef const void* (*AnyVtable_1406F6CA0)(int nOp, const Any_1406F6CA0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1406F6CA0
{
    AnyVtable_1406F6CA0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1406F6CA0* pNode;      // 0x20

    TypeInfo_1406F6CA0 Type() const
    {
        TypeInfo_1406F6CA0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1406F6CA0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1406F6CA0
{
    TypeInfo_1406F6CA0 tInfo;
};
inline BaseNode_1406F6CA0* FindBase_1406F6CA0(const IsBase_1406F6CA0& tPredicate, TypeNode_1406F6CA0* pNode)
{
    return reinterpret_cast<BaseNode_1406F6CA0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_1406F6CA0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x00000001406F6CA0
const void* sub_00000001406F6CA0(const Any_1406F6CA0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1406F6CA0 tInfo = ((TypeNode_1406F6CA0*)sub_00000001406E7860())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1406F6CA0 tStored = pAny->Type();
            return tStored == GetTypeInfo_1406F6CA0() ? pAny->Data() : nullptr;
        }
        BaseNode_1406F6CA0* pBase = FindBase_1406F6CA0(IsBase_1406F6CA0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
