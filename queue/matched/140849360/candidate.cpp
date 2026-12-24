// EnTT meta: meta_any::try_cast for one type (the type behind 0x140818380). Written by contrib/families/anycast.py.
struct StringView_140849360
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140849360
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140849360 tName;     // 0x08
    TypeInfo_140849360() : nIndex(0), nId(0), tName() {}
    TypeInfo_140849360(unsigned int nIndexIn, unsigned int nIdIn, StringView_140849360 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140849360& other) const { return nId == other.nId; }
};
int sub_0000000140844120();   // 0x0000000140844120

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140849360 GetTypeInfo_140849360()
{
    const unsigned int nIndex = sub_0000000140844120();
    const unsigned int nId = sub_0000000140844120();
    return TypeInfo_140849360(nIndex, nId, StringView_140849360{});
}

struct Object_140818380;
Object_140818380* sub_0000000140818380();   // 0x0000000140818380

// The meta type node as this function reads it: its type info first.
struct TypeNode_140849360
{
    TypeInfo_140849360 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140849360
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140849360
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140849360;
typedef const void* (*AnyVtable_140849360)(int nOp, const Any_140849360* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140849360
{
    AnyVtable_140849360 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140849360* pNode;      // 0x20

    TypeInfo_140849360 Type() const
    {
        TypeInfo_140849360 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140849360 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140849360
{
    TypeInfo_140849360 tInfo;
};
inline BaseNode_140849360* FindBase_140849360(const IsBase_140849360& tPredicate, TypeNode_140849360* pNode)
{
    return reinterpret_cast<BaseNode_140849360*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140849360*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140849360
const void* sub_0000000140849360(const Any_140849360* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140849360 tInfo = ((TypeNode_140849360*)sub_0000000140818380())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140849360 tStored = pAny->Type();
            return tStored == GetTypeInfo_140849360() ? pAny->Data() : nullptr;
        }
        BaseNode_140849360* pBase = FindBase_140849360(IsBase_140849360{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
