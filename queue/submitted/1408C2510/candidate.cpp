// EnTT meta: meta_any::try_cast for one type (the type behind 0x14088A5F0). Written by contrib/families/anycast.py.
struct StringView_1408C2510
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408C2510
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408C2510 tName;     // 0x08
    TypeInfo_1408C2510() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408C2510(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408C2510 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1408C2510& other) const { return nId == other.nId; }
};
int sub_00000001408B52E0();   // 0x00000001408B52E0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1408C2510 GetTypeInfo_1408C2510()
{
    const unsigned int nIndex = sub_00000001408B52E0();
    const unsigned int nId = sub_00000001408B52E0();
    return TypeInfo_1408C2510(nIndex, nId, StringView_1408C2510{});
}

struct Object_14088A5F0;
Object_14088A5F0* sub_000000014088A5F0();   // 0x000000014088A5F0

// The meta type node as this function reads it: its type info first.
struct TypeNode_1408C2510
{
    TypeInfo_1408C2510 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1408C2510
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408C2510
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1408C2510;
typedef const void* (*AnyVtable_1408C2510)(int nOp, const Any_1408C2510* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1408C2510
{
    AnyVtable_1408C2510 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1408C2510* pNode;      // 0x20

    TypeInfo_1408C2510 Type() const
    {
        TypeInfo_1408C2510 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1408C2510 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1408C2510
{
    TypeInfo_1408C2510 tInfo;
};
inline BaseNode_1408C2510* FindBase_1408C2510(const IsBase_1408C2510& tPredicate, TypeNode_1408C2510* pNode)
{
    return reinterpret_cast<BaseNode_1408C2510*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1408C2510*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001408C2510
const void* sub_00000001408C2510(const Any_1408C2510* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1408C2510 tInfo = ((TypeNode_1408C2510*)sub_000000014088A5F0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1408C2510 tStored = pAny->Type();
            return tStored == GetTypeInfo_1408C2510() ? pAny->Data() : nullptr;
        }
        BaseNode_1408C2510* pBase = FindBase_1408C2510(IsBase_1408C2510{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
