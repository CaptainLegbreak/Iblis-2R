// EnTT meta: meta_any::try_cast for one type (the type behind 0x140818F20). Written by contrib/families/anycast.py.
struct StringView_140847D40
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140847D40
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140847D40 tName;     // 0x08
    TypeInfo_140847D40() : nIndex(0), nId(0), tName() {}
    TypeInfo_140847D40(unsigned int nIndexIn, unsigned int nIdIn, StringView_140847D40 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140847D40& other) const { return nId == other.nId; }
};
int sub_000000014052D210();   // 0x000000014052D210

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140847D40 GetTypeInfo_140847D40()
{
    const unsigned int nIndex = sub_000000014052D210();
    const unsigned int nId = sub_000000014052D210();
    return TypeInfo_140847D40(nIndex, nId, StringView_140847D40{});
}

struct Object_140818F20;
Object_140818F20* sub_0000000140818F20();   // 0x0000000140818F20

// The meta type node as this function reads it: its type info first.
struct TypeNode_140847D40
{
    TypeInfo_140847D40 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140847D40
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140847D40
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140847D40;
typedef const void* (*AnyVtable_140847D40)(int nOp, const Any_140847D40* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140847D40
{
    AnyVtable_140847D40 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140847D40* pNode;      // 0x20

    TypeInfo_140847D40 Type() const
    {
        TypeInfo_140847D40 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140847D40 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140847D40
{
    TypeInfo_140847D40 tInfo;
};
inline BaseNode_140847D40* FindBase_140847D40(const IsBase_140847D40& tPredicate, TypeNode_140847D40* pNode)
{
    return reinterpret_cast<BaseNode_140847D40*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140847D40*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140847D40
const void* sub_0000000140847D40(const Any_140847D40* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140847D40 tInfo = ((TypeNode_140847D40*)sub_0000000140818F20())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140847D40 tStored = pAny->Type();
            return tStored == GetTypeInfo_140847D40() ? pAny->Data() : nullptr;
        }
        BaseNode_140847D40* pBase = FindBase_140847D40(IsBase_140847D40{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
