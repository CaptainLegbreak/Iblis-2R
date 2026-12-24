// EnTT meta: meta_any::try_cast for one type (the type behind 0x1406777F0). Written by contrib/families/anycast.py.
struct StringView_14068A210
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14068A210
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14068A210 tName;     // 0x08
    TypeInfo_14068A210() : nIndex(0), nId(0), tName() {}
    TypeInfo_14068A210(unsigned int nIndexIn, unsigned int nIdIn, StringView_14068A210 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14068A210& other) const { return nId == other.nId; }
};
int sub_0000000140685C90();   // 0x0000000140685C90

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14068A210 GetTypeInfo_14068A210()
{
    const unsigned int nIndex = sub_0000000140685C90();
    const unsigned int nId = sub_0000000140685C90();
    return TypeInfo_14068A210(nIndex, nId, StringView_14068A210{});
}

struct Object_1406777F0;
Object_1406777F0* sub_00000001406777F0();   // 0x00000001406777F0

// The meta type node as this function reads it: its type info first.
struct TypeNode_14068A210
{
    TypeInfo_14068A210 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_14068A210
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14068A210
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_14068A210;
typedef const void* (*AnyVtable_14068A210)(int nOp, const Any_14068A210* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14068A210
{
    AnyVtable_14068A210 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14068A210* pNode;      // 0x20

    TypeInfo_14068A210 Type() const
    {
        TypeInfo_14068A210 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14068A210 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14068A210
{
    TypeInfo_14068A210 tInfo;
};
inline BaseNode_14068A210* FindBase_14068A210(const IsBase_14068A210& tPredicate, TypeNode_14068A210* pNode)
{
    return reinterpret_cast<BaseNode_14068A210*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_14068A210*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x000000014068A210
const void* sub_000000014068A210(const Any_14068A210* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14068A210 tInfo = ((TypeNode_14068A210*)sub_00000001406777F0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14068A210 tStored = pAny->Type();
            return tStored == GetTypeInfo_14068A210() ? pAny->Data() : nullptr;
        }
        BaseNode_14068A210* pBase = FindBase_14068A210(IsBase_14068A210{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
