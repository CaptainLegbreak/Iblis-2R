// EnTT meta: meta_setter<Type, &Type::member> for one data member: try_cast the instance, allow_cast the value,
// store a copy of the value's cast, a string, in the member. Both arguments are taken by value and destroyed here.
// iblis: std:c++17
struct StringView_140548580
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_140548580
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548580 tName;     // 0x08
};

struct MetaAny_140548580;

// The meta type node as this function reads it: its type info first, its destructor at +0x90.
struct TypeNode_140548580
{
    TypeInfo_140548580 tInfo;       // 0x00
    void* apUnk18[15];
    void (*pfnDtor)(void* pInstance);   // 0x90
};

enum AnyOperation_140548580
{
    ANY_OP_DESTROY = 2,
    ANY_OP_REF = 4,
    ANY_OP_GET = 5,
};

typedef void* (*AnyVtable_140548580)(int nOp, const MetaAny_140548580* pAny, void* pOther);

// meta_any: the type-erased storage (operation table first), its own vtable and the meta type node.
struct MetaAny_140548580
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10
    void* pVtable;                  // 0x18
    TypeNode_140548580* pNode;      // 0x20

    __forceinline ~MetaAny_140548580()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_140547D90
{
    MetaAny_140548580 tAny;
};

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Blizzard's string: the capacity's top bit is set while the text is in the buffer.
struct String_140088E90
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct String_140548BD0;
struct StringView_140548BD0;
String_140548BD0* sub_0000000140548BD0(String_140548BD0* pString, const StringView_140548BD0* pSource);   // 0x0000000140548BD0

struct StringCopy_140547D90 : String_140088E90
{
    char aBuffer[0x38];             // 0x18

    __forceinline explicit StringCopy_140547D90(const void* pSource)
    {
        sub_0000000140548BD0((String_140548BD0*)this, (const StringView_140548BD0*)pSource);
    }
    __forceinline ~StringCopy_140547D90()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

struct Any_1406F83D0;
const void* sub_00000001406F83D0(const Any_1406F83D0* pAny);   // 0x00000001406F83D0
struct MetaAny_140548860;
bool sub_0000000140548860(MetaAny_140548860* pAny);   // 0x0000000140548860
struct Any_140548F30;
const void* sub_0000000140548F30(const Any_140548F30* pAny);   // 0x0000000140548F30

// The class as this setter sees it: the member at 0xB8.
struct Class_140547D90
{
    char unk0x00[0xB8];
    String_140088E90 tMember;       // 0xB8
};

// 0x00000001406F1F20
bool sub_00000001406F1F20(MetaHandle_140547D90 tInstance, MetaAny_140548580 tValue)
{
    Class_140547D90* pClass = (Class_140547D90*)sub_00000001406F83D0(reinterpret_cast<const Any_1406F83D0*>(&tInstance.tAny));
    if (pClass && sub_0000000140548860(reinterpret_cast<MetaAny_140548860*>(&tValue)))
    {
        StringCopy_140547D90 tCopy(sub_0000000140548F30(reinterpret_cast<const Any_140548F30*>(&tValue)));
        pClass->tMember.MoveFrom(tCopy);
        return true;
    }
    return false;
}
