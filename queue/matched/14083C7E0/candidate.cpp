// Ported by tools/clone_port.py from the verified 0x00000001404D7200 (sub_00000001404D7200): the same code once relocations are masked.
// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_140535F40
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140535F40
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140535F40 tName;     // 0x08
};

struct MetaAny_140535F40;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140535F40
{
    TypeInfo_140535F40 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140535F40
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140535F40)(int nOp, const MetaAny_140535F40* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140535F40
{
    AnyVtable_140535F40 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140535F40* pNode;      // 0x20

    __forceinline ~MetaAny_140535F40()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1404D7200
{
    MetaAny_140535F40 tAny;
};

struct Any_14084AB70;
const void* sub_000000014084AB70(const Any_14084AB70* pAny);   // 0x000000014084AB70
bool sub_0000000140535F40(MetaAny_140535F40* pAny);   // 0x0000000140535F40
struct Any_14054EA20;
const void* sub_000000014054EA20(const Any_14054EA20* pAny);   // 0x000000014054EA20

// The class as this setter sees it: the member at 0x0.
struct Class_1404D7200
{
    int tMember;
};

// 0x000000014083C7E0
bool sub_000000014083C7E0(MetaHandle_1404D7200 tInstance, MetaAny_140535F40 tValue)
{
    Class_1404D7200* pClass = (Class_1404D7200*)sub_000000014084AB70(reinterpret_cast<const Any_14084AB70*>(&tInstance.tAny));
    if (pClass && sub_0000000140535F40(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_000000014054EA20(reinterpret_cast<const Any_14054EA20*>(&tValue)));
        return true;
    }
    return false;
}
