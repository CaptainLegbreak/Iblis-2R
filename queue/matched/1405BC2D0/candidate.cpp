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
struct MetaHandle_1405BC2D0
{
    MetaAny_1404D9D30 tAny;
};

struct Any_1405CA1A0;
const void* sub_00000001405CA1A0(const Any_1405CA1A0* pAny);   // 0x00000001405CA1A0
struct MetaAny_1405CA280;
bool sub_00000001405CA280(MetaAny_1405CA280* pAny);   // 0x00000001405CA280
struct Any_1405CCF20;
const void* sub_00000001405CCF20(const Any_1405CCF20* pAny);   // 0x00000001405CCF20

// The class as this setter sees it: the member at 0x48.
struct Class_1405BC2D0
{
    char aUnknown00[0x48];
    int tMember;
};

// 0x00000001405BC2D0
bool sub_00000001405BC2D0(MetaHandle_1405BC2D0 tInstance, MetaAny_1404D9D30 tValue)
{
    Class_1405BC2D0* pClass = (Class_1405BC2D0*)sub_00000001405CA1A0(reinterpret_cast<const Any_1405CA1A0*>(&tInstance.tAny));
    if (pClass && sub_00000001405CA280(reinterpret_cast<MetaAny_1405CA280*>(&tValue)))
    {
        pClass->tMember = *static_cast<const int*>(sub_00000001405CCF20(reinterpret_cast<const Any_1405CCF20*>(&tValue)));
        return true;
    }
    return false;
}
