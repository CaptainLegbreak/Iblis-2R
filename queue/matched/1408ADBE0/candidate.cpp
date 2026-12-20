// Ported by tools/clone_port.py from the verified 0x0000000140545A50 (sub_0000000140545A50): the same code once relocations are masked.
// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_1405A4870
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1405A4870
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405A4870 tName;     // 0x08
};

struct MetaAny_1405A4870;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1405A4870
{
    TypeInfo_1405A4870 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1405A4870
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1405A4870)(int nOp, const MetaAny_1405A4870* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1405A4870
{
    AnyVtable_1405A4870 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1405A4870* pNode;      // 0x20

    __forceinline ~MetaAny_1405A4870()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140545A50
{
    MetaAny_1405A4870 tAny;
};

struct Any_1408BC070;
const void* sub_00000001408BC070(const Any_1408BC070* pAny);   // 0x00000001408BC070
bool sub_00000001405A4870(MetaAny_1405A4870* pAny);   // 0x00000001405A4870
struct Any_1405BD4F0;
const void* sub_00000001405BD4F0(const Any_1405BD4F0* pAny);   // 0x00000001405BD4F0

// The class as this setter sees it: the member at 0x0.
struct Class_140545A50
{
    int tMember;
};

// 0x00000001408ADBE0
bool sub_00000001408ADBE0(MetaHandle_140545A50 tInstance, MetaAny_1405A4870 tValue)
{
    Class_140545A50* pClass = (Class_140545A50*)sub_00000001408BC070(reinterpret_cast<const Any_1408BC070*>(&tInstance.tAny));
    if (pClass && sub_00000001405A4870(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_00000001405BD4F0(reinterpret_cast<const Any_1405BD4F0*>(&tValue)));
        return true;
    }
    return false;
}
