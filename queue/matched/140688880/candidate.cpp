// EnTT meta: meta_any::try_cast for one type (the type behind 0x140676F70). Written by contrib/families/anycast.py.
struct StringView_140688880
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140688880
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140688880 tName;     // 0x08
    TypeInfo_140688880() : nIndex(0), nId(0), tName() {}
    TypeInfo_140688880(unsigned int nIndexIn, unsigned int nIdIn, StringView_140688880 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140688880& other) const { return nId == other.nId; }
};
int sub_0000000140174840();   // 0x0000000140174840

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140688880 GetTypeInfo_140688880()
{
    const unsigned int nIndex = sub_0000000140174840();
    const unsigned int nId = sub_0000000140174840();
    return TypeInfo_140688880(nIndex, nId, StringView_140688880{});
}

struct Object_140676F70;
Object_140676F70* sub_0000000140676F70();   // 0x0000000140676F70

// The meta type node as this function reads it: its type info first.
struct TypeNode_140688880
{
    TypeInfo_140688880 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140688880
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140688880
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140688880;
typedef const void* (*AnyVtable_140688880)(int nOp, const Any_140688880* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140688880
{
    AnyVtable_140688880 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140688880* pNode;      // 0x20

    TypeInfo_140688880 Type() const
    {
        TypeInfo_140688880 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140688880 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140688880
{
    TypeInfo_140688880 tInfo;
};
inline BaseNode_140688880* FindBase_140688880(const IsBase_140688880& tPredicate, TypeNode_140688880* pNode)
{
    return reinterpret_cast<BaseNode_140688880*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140688880*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140688880
const void* sub_0000000140688880(const Any_140688880* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140688880 tInfo = ((TypeNode_140688880*)sub_0000000140676F70())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140688880 tStored = pAny->Type();
            return tStored == GetTypeInfo_140688880() ? pAny->Data() : nullptr;
        }
        BaseNode_140688880* pBase = FindBase_140688880(IsBase_140688880{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
