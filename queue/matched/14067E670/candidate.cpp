// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store the value's cast into the member. Both arguments are taken by value and destroyed here.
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
};

struct MetaAny_1404D9D30;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1404D9D30
{
    TypeInfo_1404D9D30 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1404D9D30
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1404D9D30)(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1404D9D30
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline ~MetaAny_1404D9D30()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_14067E670
{
    MetaAny_1404D9D30 tAny;
};

struct Any_140687700;
const void* sub_0000000140687700(const Any_140687700* pAny);   // 0x0000000140687700
struct MetaAny_140535F40;
bool sub_0000000140535F40(MetaAny_140535F40* pAny);   // 0x0000000140535F40
struct Any_14054EA20;
const void* sub_000000014054EA20(const Any_14054EA20* pAny);   // 0x000000014054EA20

// The class as this setter sees it: the member at 0x34.
struct Class_14067E670
{
    char aUnknown00[0x34];
    int tMember;
};

// 0x000000014067E670
bool sub_000000014067E670(MetaHandle_14067E670 tInstance, MetaAny_1404D9D30 tValue)
{
    Class_14067E670* pClass = (Class_14067E670*)sub_0000000140687700(reinterpret_cast<const Any_140687700*>(&tInstance.tAny));
    if (pClass && sub_0000000140535F40(reinterpret_cast<MetaAny_140535F40*>(&tValue)))
    {
        pClass->tMember = *static_cast<const int*>(sub_000000014054EA20(reinterpret_cast<const Any_14054EA20*>(&tValue)));
        return true;
    }
    return false;
}
