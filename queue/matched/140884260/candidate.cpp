// EnTT meta: meta_any::try_cast for one type (the type behind 0x1408759D0). Written by contrib/families/anycast.py.
struct StringView_140884260
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140884260
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140884260 tName;     // 0x08
    TypeInfo_140884260() : nIndex(0), nId(0), tName() {}
    TypeInfo_140884260(unsigned int nIndexIn, unsigned int nIdIn, StringView_140884260 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140884260& other) const { return nId == other.nId; }
};
int sub_0000000140883040();   // 0x0000000140883040

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140884260 GetTypeInfo_140884260()
{
    const unsigned int nIndex = sub_0000000140883040();
    const unsigned int nId = sub_0000000140883040();
    return TypeInfo_140884260(nIndex, nId, StringView_140884260{});
}

struct Object_1408759D0;
Object_1408759D0* sub_00000001408759D0();   // 0x00000001408759D0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140884260
{
    TypeInfo_140884260 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140884260
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140884260
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140884260;
typedef const void* (*AnyVtable_140884260)(int nOp, const Any_140884260* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140884260
{
    AnyVtable_140884260 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140884260* pNode;      // 0x20

    TypeInfo_140884260 Type() const
    {
        TypeInfo_140884260 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140884260 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140884260
{
    TypeInfo_140884260 tInfo;
};
inline BaseNode_140884260* FindBase_140884260(const IsBase_140884260& tPredicate, TypeNode_140884260* pNode)
{
    return reinterpret_cast<BaseNode_140884260*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140884260*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140884260
const void* sub_0000000140884260(const Any_140884260* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140884260 tInfo = ((TypeNode_140884260*)sub_00000001408759D0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140884260 tStored = pAny->Type();
            return tStored == GetTypeInfo_140884260() ? pAny->Data() : nullptr;
        }
        BaseNode_140884260* pBase = FindBase_140884260(IsBase_140884260{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
