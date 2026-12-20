// EnTT meta: meta_any::try_cast for one type (the type behind 0x140629EA0). Written by contrib/families/anycast.py.
struct StringView_140639DD0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140639DD0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140639DD0 tName;     // 0x08
    TypeInfo_140639DD0() : nIndex(0), nId(0), tName() {}
    TypeInfo_140639DD0(unsigned int nIndexIn, unsigned int nIdIn, StringView_140639DD0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140639DD0& other) const { return nId == other.nId; }
};
int sub_0000000140638370();   // 0x0000000140638370

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140639DD0 GetTypeInfo_140639DD0()
{
    const unsigned int nIndex = sub_0000000140638370();
    const unsigned int nId = sub_0000000140638370();
    return TypeInfo_140639DD0(nIndex, nId, StringView_140639DD0{});
}

struct Object_140629EA0;
Object_140629EA0* sub_0000000140629EA0();   // 0x0000000140629EA0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140639DD0
{
    TypeInfo_140639DD0 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_140639DD0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140639DD0
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140639DD0;
typedef const void* (*AnyVtable_140639DD0)(int nOp, const Any_140639DD0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140639DD0
{
    AnyVtable_140639DD0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140639DD0* pNode;      // 0x20

    TypeInfo_140639DD0 Type() const
    {
        TypeInfo_140639DD0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140639DD0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140639DD0
{
    TypeInfo_140639DD0 tInfo;
};
inline BaseNode_140639DD0* FindBase_140639DD0(const IsBase_140639DD0& tPredicate, TypeNode_140639DD0* pNode)
{
    return reinterpret_cast<BaseNode_140639DD0*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_140639DD0*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x0000000140639DD0
const void* sub_0000000140639DD0(const Any_140639DD0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140639DD0 tInfo = ((TypeNode_140639DD0*)sub_0000000140629EA0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140639DD0 tStored = pAny->Type();
            return tStored == GetTypeInfo_140639DD0() ? pAny->Data() : nullptr;
        }
        BaseNode_140639DD0* pBase = FindBase_140639DD0(IsBase_140639DD0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
