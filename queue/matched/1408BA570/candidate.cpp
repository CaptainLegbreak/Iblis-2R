// EnTT meta: meta_any::try_cast for one type (the type behind 0x140889940). Written by contrib/families/anycast.py.
struct StringView_1408BA570
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408BA570
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408BA570 tName;     // 0x08
    TypeInfo_1408BA570() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408BA570(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408BA570 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1408BA570& other) const { return nId == other.nId; }
};
int sub_000000014053D4A0();   // 0x000000014053D4A0

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1408BA570 GetTypeInfo_1408BA570()
{
    const unsigned int nIndex = sub_000000014053D4A0();
    const unsigned int nId = sub_000000014053D4A0();
    return TypeInfo_1408BA570(nIndex, nId, StringView_1408BA570{});
}

struct Descriptor_140889940;
Descriptor_140889940* sub_0000000140889940();   // 0x0000000140889940

// The meta type node as this function reads it: its type info first.
struct TypeNode_1408BA570
{
    TypeInfo_1408BA570 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1408BA570
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408BA570
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_1408BA570;
typedef const void* (*AnyVtable_1408BA570)(int nOp, const Any_1408BA570* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1408BA570
{
    AnyVtable_1408BA570 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1408BA570* pNode;      // 0x20

    TypeInfo_1408BA570 Type() const
    {
        TypeInfo_1408BA570 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1408BA570 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1408BA570
{
    TypeInfo_1408BA570 tInfo;
};
inline BaseNode_1408BA570* FindBase_1408BA570(const IsBase_1408BA570& tPredicate, TypeNode_1408BA570* pNode)
{
    return reinterpret_cast<BaseNode_1408BA570*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1408BA570*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001408BA570
const void* sub_00000001408BA570(const Any_1408BA570* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1408BA570 tInfo = ((TypeNode_1408BA570*)sub_0000000140889940())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1408BA570 tStored = pAny->Type();
            return tStored == GetTypeInfo_1408BA570() ? pAny->Data() : nullptr;
        }
        BaseNode_1408BA570* pBase = FindBase_1408BA570(IsBase_1408BA570{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
