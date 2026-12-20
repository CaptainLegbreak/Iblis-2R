// EnTT meta: meta_any::try_cast for one type (the type behind 0x14088A4E0). Written by contrib/families/anycast.py.
struct StringView_1408B8D90
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408B8D90
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408B8D90 tName;     // 0x08
    TypeInfo_1408B8D90() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408B8D90(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408B8D90 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1408B8D90& other) const { return nId == other.nId; }
};
int sub_00000001408B5340();   // 0x00000001408B5340

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1408B8D90 GetTypeInfo_1408B8D90()
{
    const unsigned int nIndex = sub_00000001408B5340();
    const unsigned int nId = sub_00000001408B5340();
    return TypeInfo_1408B8D90(nIndex, nId, StringView_1408B8D90{});
}

struct TypeDesc_14088A4E0;
const TypeDesc_14088A4E0* sub_000000014088A4E0();   // 0x000000014088A4E0

// The meta type node as this function reads it: its type info first.
struct TypeNode_1408B8D90
{
    TypeInfo_1408B8D90 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1408B8D90
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408B8D90
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1408B8D90;
typedef const void* (*AnyVtable_1408B8D90)(int nOp, const Any_1408B8D90* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1408B8D90
{
    AnyVtable_1408B8D90 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1408B8D90* pNode;      // 0x20

    TypeInfo_1408B8D90 Type() const
    {
        TypeInfo_1408B8D90 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1408B8D90 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1408B8D90
{
    TypeInfo_1408B8D90 tInfo;
};
inline BaseNode_1408B8D90* FindBase_1408B8D90(const IsBase_1408B8D90& tPredicate, TypeNode_1408B8D90* pNode)
{
    return reinterpret_cast<BaseNode_1408B8D90*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1408B8D90*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001408B8D90
const void* sub_00000001408B8D90(const Any_1408B8D90* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1408B8D90 tInfo = ((TypeNode_1408B8D90*)sub_000000014088A4E0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1408B8D90 tStored = pAny->Type();
            return tStored == GetTypeInfo_1408B8D90() ? pAny->Data() : nullptr;
        }
        BaseNode_1408B8D90* pBase = FindBase_1408B8D90(IsBase_1408B8D90{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
