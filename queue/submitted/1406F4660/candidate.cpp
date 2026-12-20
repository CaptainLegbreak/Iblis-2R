// Ported by tools/clone_port.py from the verified 0x0000000140545A50 (sub_0000000140545A50): the same code once relocations are masked.
// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store the value's cast into the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_1406F74F0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1406F74F0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406F74F0 tName;     // 0x08
};

struct MetaAny_1406F74F0;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1406F74F0
{
    TypeInfo_1406F74F0 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1406F74F0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1406F74F0)(int nOp, const MetaAny_1406F74F0* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1406F74F0
{
    AnyVtable_1406F74F0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1406F74F0* pNode;      // 0x20

    __forceinline ~MetaAny_1406F74F0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140545A50
{
    MetaAny_1406F74F0 tAny;
};

struct Any_1406F8910;
const void* sub_00000001406F8910(const Any_1406F8910* pAny);   // 0x00000001406F8910
bool sub_00000001406F74F0(MetaAny_1406F74F0* pAny);   // 0x00000001406F74F0
struct Any_1406F9E40;
const void* sub_00000001406F9E40(const Any_1406F9E40* pAny);   // 0x00000001406F9E40

// The class as this setter sees it: the member at 0x0.
struct Class_140545A50
{
    int tMember;
};

// 0x00000001406F4660
bool sub_00000001406F4660(MetaHandle_140545A50 tInstance, MetaAny_1406F74F0 tValue)
{
    Class_140545A50* pClass = (Class_140545A50*)sub_00000001406F8910(reinterpret_cast<const Any_1406F8910*>(&tInstance.tAny));
    if (pClass && sub_00000001406F74F0(&tValue))
    {
        pClass->tMember = *static_cast<const int*>(sub_00000001406F9E40(reinterpret_cast<const Any_1406F9E40*>(&tValue)));
        return true;
    }
    return false;
}
