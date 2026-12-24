// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance (inlined here), allow_cast the
// value, store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_1404D9D30
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1404D9D30
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1404D9D30 tName;     // 0x08
    TypeInfo_1404D9D30() : nIndex(0), nId(0), tName() {}
    TypeInfo_1404D9D30(unsigned int nIndexIn, unsigned int nIdIn, StringView_1404D9D30 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
    bool operator==(const TypeInfo_1404D9D30& other) const { return nId == other.nId; }
};

int sub_00000001404DC850();   // 0x00000001404DC850

// type_id<Type>(): its index and id from the shared counter, and an empty name.
__forceinline TypeInfo_1404D9D30 GetTypeInfo_140518D10()
{
    const unsigned int nIndex = sub_00000001404DC850();
    const unsigned int nId = sub_00000001404DC850();
    return TypeInfo_1404D9D30(nIndex, nId, StringView_1404D9D30{});
}

struct MetaAny_1404D9D30;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1404D9D30
{
    TypeInfo_1404D9D30 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

struct Info_1404DA400;
struct Link_1404DA400;
Link_1404DA400* sub_00000001404DA400(Info_1404DA400* pTarget, Info_1404DA400* pInfo);   // 0x00000001404DA400

// A base link: its cast function at +0x18.
struct BaseNode_140518D10
{
    void* pUnk00;                   // 0x00
    void* pNext;                    // 0x08
    void* pfnType;                  // 0x10
    void* (*pfnCast)(void* pInstance);   // 0x18
};

enum AnyOperation_1404D9D30
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
    ANY_OP_TYPE = 8,
};

typedef void* (*AnyVtable_1404D9D30)(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);

// The find_if predicate: it captures the type info by value.
struct IsBase_140518D10
{
    TypeInfo_1404D9D30 tInfo;
};
inline BaseNode_140518D10* FindBase_140518D10(const IsBase_140518D10& tPredicate, TypeNode_1404D9D30* pNode)
{
    return reinterpret_cast<BaseNode_140518D10*>(sub_00000001404DA400(
        reinterpret_cast<Info_1404DA400*>(const_cast<IsBase_140518D10*>(&tPredicate)), reinterpret_cast<Info_1404DA400*>(pNode)));
}

struct Object_14050A770;
Object_14050A770* sub_000000014050A770();   // 0x000000014050A770

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1404D9D30
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    TypeInfo_1404D9D30 Type() const
    {
        TypeInfo_1404D9D30 tInfo;
        pfnVtable(ANY_OP_TYPE, this, &tInfo);
        return tInfo;
    }

    void* Data()
    {
        AnyVtable_1404D9D30 pfn = pfnVtable;
        return pfn(ANY_OP_REF, this, nullptr);
    }

    static __forceinline void* AnyCast(MetaAny_1404D9D30* pAny)
    {
        return pAny->Type() == GetTypeInfo_140518D10() ? pAny->Data() : nullptr;
    }
    __forceinline void* TryCast()
    {
        if (pNode)
        {
            const TypeInfo_1404D9D30 tInfo = ((TypeNode_1404D9D30*)sub_000000014050A770())->tInfo;
            if (pNode->tInfo == tInfo)
            {
                return AnyCast(this);
            }
            {
                const IsBase_140518D10 tPredicate{ tInfo };
                if (BaseNode_140518D10* pBase = FindBase_140518D10(tPredicate, pNode))
                {
                    void* (*pfnCast)(void*) = pBase->pfnCast;
                    return pfnCast(Data());
                }
            }
        }
        return nullptr;
    }

    __forceinline ~MetaAny_1404D9D30()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140518D10
{
    MetaAny_1404D9D30 tAny;
    MetaAny_1404D9D30* operator->() { return &tAny; }
};

bool sub_00000001404D9D30(MetaAny_1404D9D30* pAny);   // 0x00000001404D9D30
struct Any_1404DA490;
const void* sub_00000001404DA490(const Any_1404DA490* pAny);   // 0x00000001404DA490

// The class as this setter sees it: the member at 0x0.
struct Class_140518D10
{
    int tMember;
};

// 0x0000000140518D10
bool sub_0000000140518D10(MetaHandle_140518D10 tInstance, MetaAny_1404D9D30 tValue)
{
    Class_140518D10* pClass = (Class_140518D10*)tInstance.tAny.TryCast();
    if (pClass && sub_00000001404D9D30(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_00000001404DA490(reinterpret_cast<const Any_1404DA490*>(&tValue)));
        return true;
    }
    return false;
}
