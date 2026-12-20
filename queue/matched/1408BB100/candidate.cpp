// EnTT meta: meta_any::try_cast for one type (the type behind 0x140889400), ported from 0x1405A4790 (chat 2r-cx7a):
// this one inlines the type index static and reads the object with any-op 4.
struct StringView_1408BB100
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408BB100
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408BB100 tName;     // 0x08
    TypeInfo_1408BB100() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408BB100(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408BB100 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1408BB100& other) const { return nId == other.nId; }
};
extern int g_0000000141F6C978;   // 0x0000000141F6C978
int sub_00000001408B55E0();   // 0x00000001408B55E0

// type_seq<Type>: the type's index from the shared counter, taken on first use.
__forceinline unsigned int GetTypeIndex_1408BB100()
{
    static int s_nIndex = g_0000000141F6C978++;
    return s_nIndex;
}

// type_id<Type>(): its index, its id and an empty name.
__forceinline TypeInfo_1408BB100 GetTypeInfo_1408BB100()
{
    const unsigned int nIndex = GetTypeIndex_1408BB100();
    const unsigned int nId = sub_00000001408B55E0();
    return TypeInfo_1408BB100(nIndex, nId, StringView_1408BB100{});
}

struct Object_140889400;
Object_140889400* sub_0000000140889400();   // 0x0000000140889400

// The meta type node as this function reads it: its type info first.
struct TypeNode_1408BB100
{
    TypeInfo_1408BB100 tInfo;       // 0x00
};

struct Info_140548C50;
struct Link_140548C50;
Link_140548C50* sub_0000000140548C50(Info_140548C50* pTarget, Info_140548C50* pInfo);   // 0x0000000140548C50

// A base link: its cast function at +0x18.
struct BaseNode_1408BB100
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1408BB100
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1408BB100;
typedef const void* (*AnyVtable_1408BB100)(int nOp, const Any_1408BB100* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1408BB100
{
    AnyVtable_1408BB100 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1408BB100* pNode;      // 0x20

    TypeInfo_1408BB100 Type() const
    {
        TypeInfo_1408BB100 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1408BB100 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1408BB100
{
    TypeInfo_1408BB100 tInfo;
};
inline BaseNode_1408BB100* FindBase_1408BB100(const IsBase_1408BB100& tPredicate, TypeNode_1408BB100* pNode)
{
    return reinterpret_cast<BaseNode_1408BB100*>(sub_0000000140548C50(
        reinterpret_cast<Info_140548C50*>(const_cast<IsBase_1408BB100*>(&tPredicate)), reinterpret_cast<Info_140548C50*>(pNode)));
}

// 0x00000001408BB100
const void* sub_00000001408BB100(const Any_1408BB100* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1408BB100 tInfo = ((TypeNode_1408BB100*)sub_0000000140889400())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1408BB100 tStored = pAny->Type();
            return tStored == GetTypeInfo_1408BB100() ? pAny->Data() : nullptr;
        }
        BaseNode_1408BB100* pBase = FindBase_1408BB100(IsBase_1408BB100{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
