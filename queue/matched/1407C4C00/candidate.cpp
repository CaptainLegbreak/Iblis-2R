// EnTT meta: meta_any::try_cast for one type (the type behind 0x1407BC050). Written by contrib/families/anycast.py.
struct StringView_1407C4C00
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1407C4C00
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1407C4C00 tName;     // 0x08
    TypeInfo_1407C4C00() : nIndex(0), nId(0), tName() {}
    TypeInfo_1407C4C00(unsigned int nIndexIn, unsigned int nIdIn, StringView_1407C4C00 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1407C4C00& other) const { return nId == other.nId; }
};
int sub_00000001407C3FE0();   // 0x00000001407C3FE0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1407C4C00 GetTypeInfo_1407C4C00()
{
    const unsigned int nIndex = sub_00000001407C3FE0();
    const unsigned int nId = sub_00000001407C3FE0();
    return TypeInfo_1407C4C00(nIndex, nId, StringView_1407C4C00{});
}

struct Object_1407BC050;
Object_1407BC050* sub_00000001407BC050();   // 0x00000001407BC050

// The meta type node as this function reads it: its type info first.
struct TypeNode_1407C4C00
{
    TypeInfo_1407C4C00 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_1407C4C00
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1407C4C00
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1407C4C00;
typedef const void* (*AnyVtable_1407C4C00)(int nOp, const Any_1407C4C00* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1407C4C00
{
    AnyVtable_1407C4C00 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1407C4C00* pNode;      // 0x20

    TypeInfo_1407C4C00 Type() const
    {
        TypeInfo_1407C4C00 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1407C4C00 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1407C4C00
{
    TypeInfo_1407C4C00 tInfo;
};
inline BaseNode_1407C4C00* FindBase_1407C4C00(const IsBase_1407C4C00& tPredicate, TypeNode_1407C4C00* pNode)
{
    return reinterpret_cast<BaseNode_1407C4C00*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_1407C4C00*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x00000001407C4C00
const void* sub_00000001407C4C00(const Any_1407C4C00* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1407C4C00 tInfo = ((TypeNode_1407C4C00*)sub_00000001407BC050())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1407C4C00 tStored = pAny->Type();
            return tStored == GetTypeInfo_1407C4C00() ? pAny->Data() : nullptr;
        }
        BaseNode_1407C4C00* pBase = FindBase_1407C4C00(IsBase_1407C4C00{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
