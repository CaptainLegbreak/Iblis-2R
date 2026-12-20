// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405450C0). Written by contrib/families/anycast.py.
struct StringView_140548F30
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140548F30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548F30 tName;     // 0x08
    TypeInfo_140548F30() : nIndex(0), nId(0), tName() {}
    TypeInfo_140548F30(unsigned int nIndexIn, unsigned int nIdIn, StringView_140548F30 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140548F30& other) const { return nId == other.nId; }
};
int sub_00000001405483C0();   // 0x00000001405483C0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140548F30 GetTypeInfo_140548F30()
{
    const unsigned int nIndex = sub_00000001405483C0();
    const unsigned int nId = sub_00000001405483C0();
    return TypeInfo_140548F30(nIndex, nId, StringView_140548F30{});
}

struct Object_1405450C0;
Object_1405450C0* sub_00000001405450C0();   // 0x00000001405450C0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140548F30
{
    TypeInfo_140548F30 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_140548F30
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140548F30
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140548F30;
typedef const void* (*AnyVtable_140548F30)(int nOp, const Any_140548F30* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140548F30
{
    AnyVtable_140548F30 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140548F30* pNode;      // 0x20

    TypeInfo_140548F30 Type() const
    {
        TypeInfo_140548F30 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140548F30 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140548F30
{
    TypeInfo_140548F30 tInfo;
};
inline BaseNode_140548F30* FindBase_140548F30(const IsBase_140548F30& tPredicate, TypeNode_140548F30* pNode)
{
    return reinterpret_cast<BaseNode_140548F30*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_140548F30*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x0000000140548F30
const void* sub_0000000140548F30(const Any_140548F30* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140548F30 tInfo = ((TypeNode_140548F30*)sub_00000001405450C0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140548F30 tStored = pAny->Type();
            return tStored == GetTypeInfo_140548F30() ? pAny->Data() : nullptr;
        }
        BaseNode_140548F30* pBase = FindBase_140548F30(IsBase_140548F30{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
