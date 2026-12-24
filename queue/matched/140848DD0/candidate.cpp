// EnTT meta: meta_any::try_cast for one type (the type behind 0x1408186B0). Written by contrib/families/anycast.py.
struct StringView_140848DD0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140848DD0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140848DD0 tName;     // 0x08
    TypeInfo_140848DD0() : nIndex(0), nId(0), tName() {}
    TypeInfo_140848DD0(unsigned int nIndexIn, unsigned int nIdIn, StringView_140848DD0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140848DD0& other) const { return nId == other.nId; }
};
int sub_00000001404CEE40();   // 0x00000001404CEE40

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140848DD0 GetTypeInfo_140848DD0()
{
    const unsigned int nIndex = sub_00000001404CEE40();
    const unsigned int nId = sub_00000001404CEE40();
    return TypeInfo_140848DD0(nIndex, nId, StringView_140848DD0{});
}

struct Descriptor_1408186B0;
Descriptor_1408186B0* sub_00000001408186B0();   // 0x00000001408186B0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140848DD0
{
    TypeInfo_140848DD0 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140848DD0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140848DD0
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140848DD0;
typedef const void* (*AnyVtable_140848DD0)(int nOp, const Any_140848DD0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140848DD0
{
    AnyVtable_140848DD0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140848DD0* pNode;      // 0x20

    TypeInfo_140848DD0 Type() const
    {
        TypeInfo_140848DD0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140848DD0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140848DD0
{
    TypeInfo_140848DD0 tInfo;
};
inline BaseNode_140848DD0* FindBase_140848DD0(const IsBase_140848DD0& tPredicate, TypeNode_140848DD0* pNode)
{
    return reinterpret_cast<BaseNode_140848DD0*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140848DD0*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140848DD0
const void* sub_0000000140848DD0(const Any_140848DD0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140848DD0 tInfo = ((TypeNode_140848DD0*)sub_00000001408186B0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140848DD0 tStored = pAny->Type();
            return tStored == GetTypeInfo_140848DD0() ? pAny->Data() : nullptr;
        }
        BaseNode_140848DD0* pBase = FindBase_140848DD0(IsBase_140848DD0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
