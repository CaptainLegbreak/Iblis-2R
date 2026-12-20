// EnTT meta: meta_any::try_cast for one type (the type behind 0x140912BC0). Written by contrib/families/anycast.py.
struct StringView_1409145A0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1409145A0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1409145A0 tName;     // 0x08
    TypeInfo_1409145A0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1409145A0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1409145A0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1409145A0& other) const { return nId == other.nId; }
};
int sub_00000001409142B0();   // 0x00000001409142B0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1409145A0 GetTypeInfo_1409145A0()
{
    const unsigned int nIndex = sub_00000001409142B0();
    const unsigned int nId = sub_00000001409142B0();
    return TypeInfo_1409145A0(nIndex, nId, StringView_1409145A0{});
}

struct Object_140912BC0;
Object_140912BC0* sub_0000000140912BC0();   // 0x0000000140912BC0

// The meta type node as this function reads it: its type info first.
struct TypeNode_1409145A0
{
    TypeInfo_1409145A0 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1409145A0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1409145A0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1409145A0;
typedef const void* (*AnyVtable_1409145A0)(int nOp, const Any_1409145A0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1409145A0
{
    AnyVtable_1409145A0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1409145A0* pNode;      // 0x20

    TypeInfo_1409145A0 Type() const
    {
        TypeInfo_1409145A0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1409145A0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1409145A0
{
    TypeInfo_1409145A0 tInfo;
};
inline BaseNode_1409145A0* FindBase_1409145A0(const IsBase_1409145A0& tPredicate, TypeNode_1409145A0* pNode)
{
    return reinterpret_cast<BaseNode_1409145A0*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1409145A0*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001409145A0
const void* sub_00000001409145A0(const Any_1409145A0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1409145A0 tInfo = ((TypeNode_1409145A0*)sub_0000000140912BC0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1409145A0 tStored = pAny->Type();
            return tStored == GetTypeInfo_1409145A0() ? pAny->Data() : nullptr;
        }
        BaseNode_1409145A0* pBase = FindBase_1409145A0(IsBase_1409145A0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
