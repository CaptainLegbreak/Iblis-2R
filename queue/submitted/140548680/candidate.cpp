// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405453F0). Written by contrib/families/anycast.py.
struct StringView_140548680
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140548680
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548680 tName;     // 0x08
    TypeInfo_140548680() : nIndex(0), nId(0), tName() {}
    TypeInfo_140548680(unsigned int nIndexIn, unsigned int nIdIn, StringView_140548680 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140548680& other) const { return nId == other.nId; }
};
int sub_00000001405482A0();   // 0x00000001405482A0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140548680 GetTypeInfo_140548680()
{
    const unsigned int nIndex = sub_00000001405482A0();
    const unsigned int nId = sub_00000001405482A0();
    return TypeInfo_140548680(nIndex, nId, StringView_140548680{});
}

struct Object_1405453F0;
Object_1405453F0* sub_00000001405453F0();   // 0x00000001405453F0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140548680
{
    TypeInfo_140548680 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_140548680
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140548680
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140548680;
typedef const void* (*AnyVtable_140548680)(int nOp, const Any_140548680* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140548680
{
    AnyVtable_140548680 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140548680* pNode;      // 0x20

    TypeInfo_140548680 Type() const
    {
        TypeInfo_140548680 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140548680 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140548680
{
    TypeInfo_140548680 tInfo;
};
inline BaseNode_140548680* FindBase_140548680(const IsBase_140548680& tPredicate, TypeNode_140548680* pNode)
{
    return reinterpret_cast<BaseNode_140548680*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_140548680*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x0000000140548680
const void* sub_0000000140548680(const Any_140548680* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140548680 tInfo = ((TypeNode_140548680*)sub_00000001405453F0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140548680 tStored = pAny->Type();
            return tStored == GetTypeInfo_140548680() ? pAny->Data() : nullptr;
        }
        BaseNode_140548680* pBase = FindBase_140548680(IsBase_140548680{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
