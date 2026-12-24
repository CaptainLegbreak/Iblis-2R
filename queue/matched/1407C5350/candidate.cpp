// EnTT meta: meta_any::try_cast for one type (the type behind 0x1405CE5D0). Written by contrib/families/anycast.py.
struct StringView_1407C5350
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1407C5350
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1407C5350 tName;     // 0x08
    TypeInfo_1407C5350() : nIndex(0), nId(0), tName() {}
    TypeInfo_1407C5350(unsigned int nIndexIn, unsigned int nIdIn, StringView_1407C5350 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1407C5350& other) const { return nId == other.nId; }
};
int sub_00000001404CEA20();   // 0x00000001404CEA20

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1407C5350 GetTypeInfo_1407C5350()
{
    const unsigned int nIndex = sub_00000001404CEA20();
    const unsigned int nId = sub_00000001404CEA20();
    return TypeInfo_1407C5350(nIndex, nId, StringView_1407C5350{});
}

struct Object_1405CE5D0;
Object_1405CE5D0* sub_00000001405CE5D0();   // 0x00000001405CE5D0

// The meta type node as this function reads it: its type info first.
struct TypeNode_1407C5350
{
    TypeInfo_1407C5350 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_1407C5350
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_1407C5350
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_1407C5350;
typedef const void* (*AnyVtable_1407C5350)(int nOp, const Any_1407C5350* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_1407C5350
{
    AnyVtable_1407C5350 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_1407C5350* pNode;      // 0x20

    TypeInfo_1407C5350 Type() const
    {
        TypeInfo_1407C5350 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_1407C5350 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_1407C5350
{
    TypeInfo_1407C5350 tInfo;
};
inline BaseNode_1407C5350* FindBase_1407C5350(const IsBase_1407C5350& tPredicate, TypeNode_1407C5350* pNode)
{
    return reinterpret_cast<BaseNode_1407C5350*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_1407C5350*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x00000001407C5350
const void* sub_00000001407C5350(const Any_1407C5350* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_1407C5350 tInfo = ((TypeNode_1407C5350*)sub_00000001405CE5D0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_1407C5350 tStored = pAny->Type();
            return tStored == GetTypeInfo_1407C5350() ? pAny->Data() : nullptr;
        }
        BaseNode_1407C5350* pBase = FindBase_1407C5350(IsBase_1407C5350{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
