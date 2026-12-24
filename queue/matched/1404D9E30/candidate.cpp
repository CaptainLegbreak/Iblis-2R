// EnTT meta: meta_any::try_cast for one type (the type behind 0x1404D6BA0). Written by contrib/families/anycast.py.
struct StringView_1404D9E30
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1404D9E30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1404D9E30 tName;     // 0x08
    TypeInfo_1404D9E30() : nIndex(0), nId(0), tName() {}
    TypeInfo_1404D9E30(unsigned int nIndexIn, unsigned int nIdIn, StringView_1404D9E30 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1404D9E30& other) const { return nId == other.nId; }
};
int sub_00000001404D9A50();   // 0x00000001404D9A50

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1404D9E30 GetTypeInfo_1404D9E30()
{
    const unsigned int nIndex = sub_00000001404D9A50();
    const unsigned int nId = sub_00000001404D9A50();
    return TypeInfo_1404D9E30(nIndex, nId, StringView_1404D9E30{});
}

struct Object_1404D6BA0;
Object_1404D6BA0* sub_00000001404D6BA0();   // 0x00000001404D6BA0

// The meta type node as this function reads it: its type info first.
struct TypeNode_1404D9E30
{
    TypeInfo_1404D9E30 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_1404D9E30
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1404D9E30
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1404D9E30;
typedef const void* (*AnyVtable_1404D9E30)(int nOp, const Any_1404D9E30* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1404D9E30
{
    AnyVtable_1404D9E30 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1404D9E30* pNode;      // 0x20

    TypeInfo_1404D9E30 Type() const
    {
        TypeInfo_1404D9E30 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1404D9E30 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1404D9E30
{
    TypeInfo_1404D9E30 tInfo;
};
inline BaseNode_1404D9E30* FindBase_1404D9E30(const IsBase_1404D9E30& tPredicate, TypeNode_1404D9E30* pNode)
{
    return reinterpret_cast<BaseNode_1404D9E30*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_1404D9E30*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x00000001404D9E30
const void* sub_00000001404D9E30(const Any_1404D9E30* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1404D9E30 tInfo = ((TypeNode_1404D9E30*)sub_00000001404D6BA0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1404D9E30 tStored = pAny->Type();
            return tStored == GetTypeInfo_1404D9E30() ? pAny->Data() : nullptr;
        }
        BaseNode_1404D9E30* pBase = FindBase_1404D9E30(IsBase_1404D9E30{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
