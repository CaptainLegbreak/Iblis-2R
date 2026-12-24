// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405BA750). Written by contrib/families/anycast.py.
struct StringView_1405CCF20
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405CCF20
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405CCF20 tName;     // 0x08
    TypeInfo_1405CCF20() : nIndex(0), nId(0), tName() {}
    TypeInfo_1405CCF20(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405CCF20 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1405CCF20& other) const { return nId == other.nId; }
};
int sub_00000001405C8940();   // 0x00000001405C8940

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1405CCF20 GetTypeInfo_1405CCF20()
{
    const unsigned int nIndex = sub_00000001405C8940();
    const unsigned int nId = sub_00000001405C8940();
    return TypeInfo_1405CCF20(nIndex, nId, StringView_1405CCF20{});
}

struct Object_1405BA750;
Object_1405BA750* sub_00000001405BA750();   // 0x00000001405BA750

// The meta type node as this function reads it: its type info first.
struct TypeNode_1405CCF20
{
    TypeInfo_1405CCF20 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_1405CCF20
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1405CCF20
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1405CCF20;
typedef const void* (*AnyVtable_1405CCF20)(int nOp, const Any_1405CCF20* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1405CCF20
{
    AnyVtable_1405CCF20 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1405CCF20* pNode;      // 0x20

    TypeInfo_1405CCF20 Type() const
    {
        TypeInfo_1405CCF20 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1405CCF20 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1405CCF20
{
    TypeInfo_1405CCF20 tInfo;
};
inline BaseNode_1405CCF20* FindBase_1405CCF20(const IsBase_1405CCF20& tPredicate, TypeNode_1405CCF20* pNode)
{
    return reinterpret_cast<BaseNode_1405CCF20*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_1405CCF20*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x00000001405CCF20
const void* sub_00000001405CCF20(const Any_1405CCF20* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1405CCF20 tInfo = ((TypeNode_1405CCF20*)sub_00000001405BA750())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1405CCF20 tStored = pAny->Type();
            return tStored == GetTypeInfo_1405CCF20() ? pAny->Data() : nullptr;
        }
        BaseNode_1405CCF20* pBase = FindBase_1405CCF20(IsBase_1405CCF20{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
