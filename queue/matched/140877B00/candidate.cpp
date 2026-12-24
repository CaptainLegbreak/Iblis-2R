// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store a copy of the value's cast, a string, in the member. Both arguments are taken by value and destroyed here.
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
struct MetaHandle_140877B00
{
    MetaAny_1404D9D30 tAny;
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Blizzard's string: the capacity's top bit is set while the text is in the buffer.
struct String_14007A040
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct String_1400357E0;
struct View_1400F2880;
String_1400357E0* sub_00000001400F2880(String_1400357E0* pString, const View_1400F2880* pSource);   // 0x00000001400F2880

struct StringCopy_140877B00 : String_14007A040
{
    char aBuffer[0xA8];             // 0x18

    __forceinline explicit StringCopy_140877B00(const void* pSource)
    {
        sub_00000001400F2880((String_1400357E0*)this, (const View_1400F2880*)pSource);
    }
    __forceinline ~StringCopy_140877B00()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};

struct Any_140883DE0;
const void* sub_0000000140883DE0(const Any_140883DE0* pAny);   // 0x0000000140883DE0
struct MetaAny_140535C80;
bool sub_0000000140535C80(MetaAny_140535C80* pAny);   // 0x0000000140535C80
struct Any_14054E680;
const void* sub_000000014054E680(const Any_14054E680* pAny);   // 0x000000014054E680

// The class as this setter sees it: the member at 0x150.
struct Class_140877B00
{
    char unk0x00[0x150];
    String_14007A040 tMember;       // 0x150
};

// 0x0000000140877B00
bool sub_0000000140877B00(MetaHandle_140877B00 tInstance, MetaAny_1404D9D30 tValue)
{
    Class_140877B00* pClass = (Class_140877B00*)sub_0000000140883DE0(reinterpret_cast<const Any_140883DE0*>(&tInstance.tAny));
    if (pClass && sub_0000000140535C80(reinterpret_cast<MetaAny_140535C80*>(&tValue)))
    {
        StringCopy_140877B00 tCopy(sub_000000014054E680(reinterpret_cast<const Any_14054E680*>(&tValue)));
        pClass->tMember.MoveFrom(tCopy);
        return true;
    }
    return false;
}
