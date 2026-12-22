// EnTT meta: a data setter that goes through a function: try_cast the instance, allow_cast the value,
// pass the value's cast to the function. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_1406F76D0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1406F76D0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1406F76D0 tName;     // 0x08
};

struct MetaAny_1406F76D0;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_1406F76D0
{
    TypeInfo_1406F76D0 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_1406F76D0
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_1406F76D0)(int nOp, const MetaAny_1406F76D0* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_1406F76D0
{
    AnyVtable_1406F76D0 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_1406F76D0* pNode;      // 0x20

    __forceinline ~MetaAny_1406F76D0()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1406EF070
{
    MetaAny_1406F76D0 tAny;
};

struct Any_1406F75F0;
const void* sub_00000001406F75F0(const Any_1406F75F0* pAny);   // 0x00000001406F75F0
bool sub_00000001406F76D0(MetaAny_1406F76D0* pAny);   // 0x00000001406F76D0
struct Any_1406FA160;
const void* sub_00000001406FA160(const Any_1406FA160* pAny);   // 0x00000001406FA160

// The class, opaque here, and the function that sets it from the text.
struct Code_1407086C0;
void sub_00000001407086C0(Code_1407086C0* pCode, const char* szText);   // 0x00000001407086C0

// 0x00000001406EF070
bool sub_00000001406EF070(MetaHandle_1406EF070 tInstance, MetaAny_1406F76D0 tValue)
{
    Code_1407086C0* pClass = (Code_1407086C0*)(sub_00000001406F75F0(reinterpret_cast<const Any_1406F75F0*>(&tInstance.tAny)));
    if (pClass && sub_00000001406F76D0(&tValue))
    {
        sub_00000001407086C0(pClass, *static_cast<const char* const*>(sub_00000001406FA160(reinterpret_cast<const Any_1406FA160*>(&tValue))));
        return true;
    }
    return false;
}
