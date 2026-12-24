// EnTT meta: meta_any::try_cast for one type (the type behind 0x1408185A0). Written by contrib/families/anycast.py.
struct StringView_140849070
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140849070
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140849070 tName;     // 0x08
    TypeInfo_140849070() : nIndex(0), nId(0), tName() {}
    TypeInfo_140849070(unsigned int nIndexIn, unsigned int nIdIn, StringView_140849070 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140849070& other) const { return nId == other.nId; }
};
int sub_00000001404CEC00();   // 0x00000001404CEC00

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140849070 GetTypeInfo_140849070()
{
    const unsigned int nIndex = sub_00000001404CEC00();
    const unsigned int nId = sub_00000001404CEC00();
    return TypeInfo_140849070(nIndex, nId, StringView_140849070{});
}

struct Descriptor_1408185A0;
Descriptor_1408185A0* sub_00000001408185A0();   // 0x00000001408185A0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140849070
{
    TypeInfo_140849070 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140849070
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140849070
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140849070;
typedef const void* (*AnyVtable_140849070)(int nOp, const Any_140849070* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140849070
{
    AnyVtable_140849070 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140849070* pNode;      // 0x20

    TypeInfo_140849070 Type() const
    {
        TypeInfo_140849070 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140849070 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140849070
{
    TypeInfo_140849070 tInfo;
};
inline BaseNode_140849070* FindBase_140849070(const IsBase_140849070& tPredicate, TypeNode_140849070* pNode)
{
    return reinterpret_cast<BaseNode_140849070*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140849070*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140849070
const void* sub_0000000140849070(const Any_140849070* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140849070 tInfo = ((TypeNode_140849070*)sub_00000001408185A0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140849070 tStored = pAny->Type();
            return tStored == GetTypeInfo_140849070() ? pAny->Data() : nullptr;
        }
        BaseNode_140849070* pBase = FindBase_140849070(IsBase_140849070{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
