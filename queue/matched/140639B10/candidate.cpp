// EnTT meta: meta_any::try_cast for one type (the type behind 0x14062A1D0). Written by contrib/families/anycast.py.
struct StringView_140639B10
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140639B10
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140639B10 tName;     // 0x08
    TypeInfo_140639B10() : nIndex(0), nId(0), tName() {}
    TypeInfo_140639B10(unsigned int nIndexIn, unsigned int nIdIn, StringView_140639B10 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140639B10& other) const { return nId == other.nId; }
};
int sub_0000000140638250();   // 0x0000000140638250

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140639B10 GetTypeInfo_140639B10()
{
    const unsigned int nIndex = sub_0000000140638250();
    const unsigned int nId = sub_0000000140638250();
    return TypeInfo_140639B10(nIndex, nId, StringView_140639B10{});
}

struct Object_14062A1D0;
Object_14062A1D0* sub_000000014062A1D0();   // 0x000000014062A1D0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140639B10
{
    TypeInfo_140639B10 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_140639B10
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140639B10
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140639B10;
typedef const void* (*AnyVtable_140639B10)(int nOp, const Any_140639B10* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140639B10
{
    AnyVtable_140639B10 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140639B10* pNode;      // 0x20

    TypeInfo_140639B10 Type() const
    {
        TypeInfo_140639B10 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140639B10 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140639B10
{
    TypeInfo_140639B10 tInfo;
};
inline BaseNode_140639B10* FindBase_140639B10(const IsBase_140639B10& tPredicate, TypeNode_140639B10* pNode)
{
    return reinterpret_cast<BaseNode_140639B10*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_140639B10*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x0000000140639B10
const void* sub_0000000140639B10(const Any_140639B10* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140639B10 tInfo = ((TypeNode_140639B10*)sub_000000014062A1D0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140639B10 tStored = pAny->Type();
            return tStored == GetTypeInfo_140639B10() ? pAny->Data() : nullptr;
        }
        BaseNode_140639B10* pBase = FindBase_140639B10(IsBase_140639B10{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
