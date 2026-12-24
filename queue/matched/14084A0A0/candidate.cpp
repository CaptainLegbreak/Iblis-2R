// EnTT meta: meta_any::try_cast for one type (the type behind 0x140817F50). Written by contrib/families/anycast.py.
struct StringView_14084A0A0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_14084A0A0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14084A0A0 tName;     // 0x08
    TypeInfo_14084A0A0() : nIndex(0), nId(0), tName() {}
    TypeInfo_14084A0A0(unsigned int nIndexIn, unsigned int nIdIn, StringView_14084A0A0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_14084A0A0& other) const { return nId == other.nId; }
};
int sub_0000000140844240();   // 0x0000000140844240

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_14084A0A0 GetTypeInfo_14084A0A0()
{
    const unsigned int nIndex = sub_0000000140844240();
    const unsigned int nId = sub_0000000140844240();
    return TypeInfo_14084A0A0(nIndex, nId, StringView_14084A0A0{});
}

struct Descriptor_140817F50;
Descriptor_140817F50* sub_0000000140817F50();   // 0x0000000140817F50

// The meta type node as this function reads it: its type info first.
struct TypeNode_14084A0A0
{
    TypeInfo_14084A0A0 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_14084A0A0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_14084A0A0
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_14084A0A0;
typedef const void* (*AnyVtable_14084A0A0)(int nOp, const Any_14084A0A0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_14084A0A0
{
    AnyVtable_14084A0A0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_14084A0A0* pNode;      // 0x20

    TypeInfo_14084A0A0 Type() const
    {
        TypeInfo_14084A0A0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_14084A0A0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_14084A0A0
{
    TypeInfo_14084A0A0 tInfo;
};
inline BaseNode_14084A0A0* FindBase_14084A0A0(const IsBase_14084A0A0& tPredicate, TypeNode_14084A0A0* pNode)
{
    return reinterpret_cast<BaseNode_14084A0A0*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_14084A0A0*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x000000014084A0A0
const void* sub_000000014084A0A0(const Any_14084A0A0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_14084A0A0 tInfo = ((TypeNode_14084A0A0*)sub_0000000140817F50())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_14084A0A0 tStored = pAny->Type();
            return tStored == GetTypeInfo_14084A0A0() ? pAny->Data() : nullptr;
        }
        BaseNode_14084A0A0* pBase = FindBase_14084A0A0(IsBase_14084A0A0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
