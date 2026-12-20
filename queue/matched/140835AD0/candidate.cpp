// EnTT meta: meta_any::try_cast for one type (the type behind 0x14082D3B0), ported from 0x1405A4790 (chat 2r-cx7a):
// this one inlines the type index static and reads the object with any-op 4.
struct StringView_140835AD0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140835AD0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140835AD0 tName;     // 0x08
    TypeInfo_140835AD0() : nIndex(0), nId(0), tName() {}
    TypeInfo_140835AD0(unsigned int nIndexIn, unsigned int nIdIn, StringView_140835AD0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140835AD0& other) const { return nId == other.nId; }
};
extern int g_0000000141F6C978;   // 0x0000000141F6C978
int sub_00000001405D0B60();   // 0x00000001405D0B60

// type_seq<Type>: the type's index from the shared counter, taken on first use.
__forceinline unsigned int GetTypeIndex_140835AD0()
{
    static int s_nIndex = g_0000000141F6C978++;
    return s_nIndex;
}

// type_id<Type>(): its index, its id and an empty name.
__forceinline TypeInfo_140835AD0 GetTypeInfo_140835AD0()
{
    const unsigned int nIndex = GetTypeIndex_140835AD0();
    const unsigned int nId = sub_00000001405D0B60();
    return TypeInfo_140835AD0(nIndex, nId, StringView_140835AD0{});
}

struct Object_14082D3B0;
Object_14082D3B0* sub_000000014082D3B0();   // 0x000000014082D3B0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140835AD0
{
    TypeInfo_140835AD0 tInfo;       // 0x00
};

struct Info_1405EDE80;
struct Link_1405EDE80;
Link_1405EDE80* sub_00000001405EDE80(Info_1405EDE80* pTarget, Info_1405EDE80* pInfo);   // 0x00000001405EDE80

// A base link: its cast function at +0x18.
struct BaseNode_140835AD0
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140835AD0
{
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

struct Any_140835AD0;
typedef const void* (*AnyVtable_140835AD0)(int nOp, const Any_140835AD0* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140835AD0
{
    AnyVtable_140835AD0 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140835AD0* pNode;      // 0x20

    TypeInfo_140835AD0 Type() const
    {
        TypeInfo_140835AD0 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140835AD0 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140835AD0
{
    TypeInfo_140835AD0 tInfo;
};
inline BaseNode_140835AD0* FindBase_140835AD0(const IsBase_140835AD0& tPredicate, TypeNode_140835AD0* pNode)
{
    return reinterpret_cast<BaseNode_140835AD0*>(sub_00000001405EDE80(
        reinterpret_cast<Info_1405EDE80*>(const_cast<IsBase_140835AD0*>(&tPredicate)), reinterpret_cast<Info_1405EDE80*>(pNode)));
}

// 0x0000000140835AD0
const void* sub_0000000140835AD0(const Any_140835AD0* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140835AD0 tInfo = ((TypeNode_140835AD0*)sub_000000014082D3B0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140835AD0 tStored = pAny->Type();
            return tStored == GetTypeInfo_140835AD0() ? pAny->Data() : nullptr;
        }
        BaseNode_140835AD0* pBase = FindBase_140835AD0(IsBase_140835AD0{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
