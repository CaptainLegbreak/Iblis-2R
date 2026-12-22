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
struct MetaHandle_14088DBE0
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
struct String_140237810;
struct StringView_140237810;
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810

struct StringCopy_14088DBE0 : String_140088E90
{
    char aBuffer[0x48];             // 0x18

    __forceinline explicit StringCopy_14088DBE0(const void* pSource)
    {
        sub_0000000140237810((String_140237810*)this, (const StringView_140237810*)pSource);
    }
    __forceinline ~StringCopy_14088DBE0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

struct Any_1408B8D90;
const void* sub_00000001408B8D90(const Any_1408B8D90* pAny);   // 0x00000001408B8D90
struct MetaAny_1405A42D0;
bool sub_00000001405A42D0(MetaAny_1405A42D0* pAny);   // 0x00000001405A42D0
struct Any_1405BCDD0;
const void* sub_00000001405BCDD0(const Any_1405BCDD0* pAny);   // 0x00000001405BCDD0

// The class as this setter sees it: the member at 0xE8.
struct Class_14088DBE0
{
    char unk0x00[0xE8];
    String_140088E90 tMember;       // 0xE8
};

// 0x000000014088DBE0
bool sub_000000014088DBE0(MetaHandle_14088DBE0 tInstance, MetaAny_140548580 tValue)
{
    Class_14088DBE0* pClass = (Class_14088DBE0*)sub_00000001408B8D90(reinterpret_cast<const Any_1408B8D90*>(&tInstance.tAny));
    if (pClass && sub_00000001405A42D0(reinterpret_cast<MetaAny_1405A42D0*>(&tValue)))
    {
        StringCopy_14088DBE0 tCopy(sub_00000001405BCDD0(reinterpret_cast<const Any_1405BCDD0*>(&tValue)));
        pClass->tMember.MoveFrom(tCopy);
        return true;
    }
    return false;
}
