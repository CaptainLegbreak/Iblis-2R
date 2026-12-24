// EnTT meta: meta_any::try_cast for one type (the type behind 0x140875D00). Written by contrib/families/anycast.py.
struct StringView_140884740
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140884740
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140884740 tName;     // 0x08
    TypeInfo_140884740() : nIndex(0), nId(0), tName() {}
    TypeInfo_140884740(unsigned int nIndexIn, unsigned int nIdIn, StringView_140884740 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140884740& other) const { return nId == other.nId; }
};
int sub_0000000140882F20();   // 0x0000000140882F20

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140884740 GetTypeInfo_140884740()
{
    const unsigned int nIndex = sub_0000000140882F20();
    const unsigned int nId = sub_0000000140882F20();
    return TypeInfo_140884740(nIndex, nId, StringView_140884740{});
}

struct TypeDesc_140875D00;
const TypeDesc_140875D00* sub_0000000140875D00();   // 0x0000000140875D00

// The meta type node as this function reads it: its type info first.
struct TypeNode_140884740
{
    TypeInfo_140884740 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140884740
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140884740
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140884740;
typedef const void* (*AnyVtable_140884740)(int nOp, const Any_140884740* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140884740
{
    AnyVtable_140884740 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140884740* pNode;      // 0x20

    TypeInfo_140884740 Type() const
    {
        TypeInfo_140884740 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140884740 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140884740
{
    TypeInfo_140884740 tInfo;
};
inline BaseNode_140884740* FindBase_140884740(const IsBase_140884740& tPredicate, TypeNode_140884740* pNode)
{
    return reinterpret_cast<BaseNode_140884740*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140884740*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140884740
const void* sub_0000000140884740(const Any_140884740* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140884740 tInfo = ((TypeNode_140884740*)sub_0000000140875D00())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140884740 tStored = pAny->Type();
            return tStored == GetTypeInfo_140884740() ? pAny->Data() : nullptr;
        }
        BaseNode_140884740* pBase = FindBase_140884740(IsBase_140884740{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
