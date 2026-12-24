// EnTT meta: meta_any::try_cast for one type (the type behind 0x14050AAA0). Written by contrib/families/anycast.py.
struct StringView_140535D80
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140535D80
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140535D80 tName;     // 0x08
    TypeInfo_140535D80() : nIndex(0), nId(0), tName() {}
    TypeInfo_140535D80(unsigned int nIndexIn, unsigned int nIdIn, StringView_140535D80 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140535D80& other) const { return nId == other.nId; }
};
int sub_000000014052C760();   // 0x000000014052C760

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140535D80 GetTypeInfo_140535D80()
{
    const unsigned int nIndex = sub_000000014052C760();
    const unsigned int nId = sub_000000014052C760();
    return TypeInfo_140535D80(nIndex, nId, StringView_140535D80{});
}

struct Object_14050AAA0;
Object_14050AAA0* sub_000000014050AAA0();   // 0x000000014050AAA0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140535D80
{
    TypeInfo_140535D80 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140535D80
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140535D80
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140535D80;
typedef const void* (*AnyVtable_140535D80)(int nOp, const Any_140535D80* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140535D80
{
    AnyVtable_140535D80 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140535D80* pNode;      // 0x20

    TypeInfo_140535D80 Type() const
    {
        TypeInfo_140535D80 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140535D80 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140535D80
{
    TypeInfo_140535D80 tInfo;
};
inline BaseNode_140535D80* FindBase_140535D80(const IsBase_140535D80& tPredicate, TypeNode_140535D80* pNode)
{
    return reinterpret_cast<BaseNode_140535D80*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140535D80*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140535D80
const void* sub_0000000140535D80(const Any_140535D80* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140535D80 tInfo = ((TypeNode_140535D80*)sub_000000014050AAA0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140535D80 tStored = pAny->Type();
            return tStored == GetTypeInfo_140535D80() ? pAny->Data() : nullptr;
        }
        BaseNode_140535D80* pBase = FindBase_140535D80(IsBase_140535D80{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
