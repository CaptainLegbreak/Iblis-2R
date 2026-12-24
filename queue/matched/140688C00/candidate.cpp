// EnTT meta: meta_any::try_cast for one type (the type behind 0x140676B30). Written by contrib/families/anycast.py.
struct StringView_140688C00
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140688C00
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140688C00 tName;     // 0x08
    TypeInfo_140688C00() : nIndex(0), nId(0), tName() {}
    TypeInfo_140688C00(unsigned int nIndexIn, unsigned int nIdIn, StringView_140688C00 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140688C00& other) const { return nId == other.nId; }
};
int sub_000000014052C700();   // 0x000000014052C700

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140688C00 GetTypeInfo_140688C00()
{
    const unsigned int nIndex = sub_000000014052C700();
    const unsigned int nId = sub_000000014052C700();
    return TypeInfo_140688C00(nIndex, nId, StringView_140688C00{});
}

struct Object_140676B30;
Object_140676B30* sub_0000000140676B30();   // 0x0000000140676B30

// The meta type node as this function reads it: its type info first.
struct TypeNode_140688C00
{
    TypeInfo_140688C00 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140688C00
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140688C00
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140688C00;
typedef const void* (*AnyVtable_140688C00)(int nOp, const Any_140688C00* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140688C00
{
    AnyVtable_140688C00 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140688C00* pNode;      // 0x20

    TypeInfo_140688C00 Type() const
    {
        TypeInfo_140688C00 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140688C00 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140688C00
{
    TypeInfo_140688C00 tInfo;
};
inline BaseNode_140688C00* FindBase_140688C00(const IsBase_140688C00& tPredicate, TypeNode_140688C00* pNode)
{
    return reinterpret_cast<BaseNode_140688C00*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140688C00*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140688C00
const void* sub_0000000140688C00(const Any_140688C00* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140688C00 tInfo = ((TypeNode_140688C00*)sub_0000000140676B30())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140688C00 tStored = pAny->Type();
            return tStored == GetTypeInfo_140688C00() ? pAny->Data() : nullptr;
        }
        BaseNode_140688C00* pBase = FindBase_140688C00(IsBase_140688C00{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
