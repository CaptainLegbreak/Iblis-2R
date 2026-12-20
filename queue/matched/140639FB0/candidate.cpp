// EnTT meta: meta_any::try_cast for one type (the type behind 0x140629EA0). Written by contrib/families/anycast.py.
struct StringView_140639FB0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140639FB0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140639FB0 tName;     // 0x08
    TypeInfo_140639FB0() : nIndex(0), nId(0), tName() {}
    TypeInfo_140639FB0(unsigned int nIndexIn, unsigned int nIdIn, StringView_140639FB0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140639FB0& other) const { return nId == other.nId; }
};
int sub_0000000140638370();   // 0x0000000140638370

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140639FB0 GetTypeInfo_140639FB0()
{
    const unsigned int nIndex = sub_0000000140638370();
    const unsigned int nId = sub_0000000140638370();
    return TypeInfo_140639FB0(nIndex, nId, StringView_140639FB0{});
}

struct Object_140629EA0;
Object_140629EA0* sub_0000000140629EA0();   // 0x0000000140629EA0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140639FB0
{
    TypeInfo_140639FB0 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_140639FB0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140639FB0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140639FB0;
typedef const void* (*AnyVtable_140639FB0)(int nOp, const Any_140639FB0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140639FB0
{
    AnyVtable_140639FB0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140639FB0* pNode;      // 0x20

    TypeInfo_140639FB0 Type() const
    {
        TypeInfo_140639FB0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140639FB0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140639FB0
{
    TypeInfo_140639FB0 tInfo;
};
inline BaseNode_140639FB0* FindBase_140639FB0(const IsBase_140639FB0& tPredicate, TypeNode_140639FB0* pNode)
{
    return reinterpret_cast<BaseNode_140639FB0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_140639FB0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x0000000140639FB0
const void* sub_0000000140639FB0(const Any_140639FB0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140639FB0 tInfo = ((TypeNode_140639FB0*)sub_0000000140629EA0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140639FB0 tStored = pAny->Type();
            return tStored == GetTypeInfo_140639FB0() ? pAny->Data() : nullptr;
        }
        BaseNode_140639FB0* pBase = FindBase_140639FB0(IsBase_140639FB0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
