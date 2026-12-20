// EnTT meta: meta_any::try_cast for one type (the type behind 0x140609BC0). Written by contrib/families/anycast.py.
struct StringView_14060B750
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14060B750
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14060B750 tName;     // 0x08
    TypeInfo_14060B750() : nIndex(0), nId(0), tName() {}
    TypeInfo_14060B750(unsigned int nIndexIn, unsigned int nIdIn, StringView_14060B750 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14060B750& other) const { return nId == other.nId; }
};
int sub_000000014060AF50();   // 0x000000014060AF50

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14060B750 GetTypeInfo_14060B750()
{
    const unsigned int nIndex = sub_000000014060AF50();
    const unsigned int nId = sub_000000014060AF50();
    return TypeInfo_14060B750(nIndex, nId, StringView_14060B750{});
}

struct Object_140609BC0;
Object_140609BC0* sub_0000000140609BC0();   // 0x0000000140609BC0

// The meta type node as this function reads it: its type info first.
struct TypeNode_14060B750
{
    TypeInfo_14060B750 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_14060B750
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14060B750
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14060B750;
typedef const void* (*AnyVtable_14060B750)(int nOp, const Any_14060B750* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14060B750
{
    AnyVtable_14060B750 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14060B750* pNode;      // 0x20

    TypeInfo_14060B750 Type() const
    {
        TypeInfo_14060B750 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14060B750 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14060B750
{
    TypeInfo_14060B750 tInfo;
};
inline BaseNode_14060B750* FindBase_14060B750(const IsBase_14060B750& tPredicate, TypeNode_14060B750* pNode)
{
    return reinterpret_cast<BaseNode_14060B750*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_14060B750*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x000000014060B750
const void* sub_000000014060B750(const Any_14060B750* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14060B750 tInfo = ((TypeNode_14060B750*)sub_0000000140609BC0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14060B750 tStored = pAny->Type();
            return tStored == GetTypeInfo_14060B750() ? pAny->Data() : nullptr;
        }
        BaseNode_14060B750* pBase = FindBase_14060B750(IsBase_14060B750{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
