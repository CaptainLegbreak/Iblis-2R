// EnTT meta: meta_any::try_cast for one type (the type behind 0x1408185A0). Written by contrib/families/anycast.py.
struct StringView_140848F90
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140848F90
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140848F90 tName;     // 0x08
    TypeInfo_140848F90() : nIndex(0), nId(0), tName() {}
    TypeInfo_140848F90(unsigned int nIndexIn, unsigned int nIdIn, StringView_140848F90 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_140848F90& other) const { return nId == other.nId; }
};
int sub_00000001404CEC00();   // 0x00000001404CEC00

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_140848F90 GetTypeInfo_140848F90()
{
    const unsigned int nIndex = sub_00000001404CEC00();
    const unsigned int nId = sub_00000001404CEC00();
    return TypeInfo_140848F90(nIndex, nId, StringView_140848F90{});
}

struct Descriptor_1408185A0;
Descriptor_1408185A0* sub_00000001408185A0();   // 0x00000001408185A0

// The meta type node as this function reads it: its type info first.
struct TypeNode_140848F90
{
    TypeInfo_140848F90 tInfo;       // 0x00
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140848F90
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    const void* (*pfnCast)(const void* pInstance);   // 0x18
};

enum AnyOperation_140848F90
{
    ANY_OP_GET = 4,
    ANY_OP_TYPE = 8,
};

struct Any_140848F90;
typedef const void* (*AnyVtable_140848F90)(int nOp, const Any_140848F90* pAny, void* pOther);

// meta_any: the type-erased storage with its operation table first, then the meta type node.
struct Any_140848F90
{
    AnyVtable_140848F90 pfnVtable;  // 0x00
    char aStorage[0x18];            // 0x08
    TypeNode_140848F90* pNode;      // 0x20

    TypeInfo_140848F90 Type() const
    {
        TypeInfo_140848F90 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }
    const void* Data() const
    {
        AnyVtable_140848F90 pfn = pfnVtable;
        return pfn(ANY_OP_GET, this, nullptr);
    }
};

// The find_if predicate: it captures the type info by value.
struct IsBase_140848F90
{
    TypeInfo_140848F90 tInfo;
};
inline BaseNode_140848F90* FindBase_140848F90(const IsBase_140848F90& tPredicate, TypeNode_140848F90* pNode)
{
    return reinterpret_cast<BaseNode_140848F90*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140848F90*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

// 0x0000000140848F90
const void* sub_0000000140848F90(const Any_140848F90* pAny)
{
    if (pAny->pNode)
    {
        const TypeInfo_140848F90 tInfo = ((TypeNode_140848F90*)sub_00000001408185A0())->tInfo;
        if (pAny->pNode->tInfo == tInfo)
        {
            const TypeInfo_140848F90 tStored = pAny->Type();
            return tStored == GetTypeInfo_140848F90() ? pAny->Data() : nullptr;
        }
        BaseNode_140848F90* pBase = FindBase_140848F90(IsBase_140848F90{ tInfo }, pAny->pNode);
        if (pBase)
        {
            const void* (*pfnCast)(const void*) = pBase->pfnCast;
            return pfnCast(pAny->Data());
        }
    }
    return nullptr;
}
