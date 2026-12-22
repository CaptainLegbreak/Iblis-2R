// iblis: std:c++17
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// EnTT meta: meta_getter<Type, &Type::member> for one data member: a meta_any holding a copy of the member, or an
// empty one when the instance is not a Type. The handle is taken by value and destroyed here.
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
};

typedef void* (*AnyVtable_140548580)(int nOp, const MetaAny_140548580* pAny, void* pOther);

int sub_0000000140087430();   // 0x0000000140087430
void* sub_0000000140549230(int nOp, const MetaAny_140548580* pAny, void* pOther);   // 0x0000000140549230
void sub_000000014005F410();   // 0x000000014005F410
struct Object_1405450C0;
Object_1405450C0* sub_00000001405450C0();   // 0x00000001405450C0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 0x30-character buffer of its own; the capacity's top bit marks that buffer.
struct String_1400AD430
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x30];             // 0x18

    String_1400AD430(const char* pText);   // 0x00000001400AD430
    ~String_1400AD430()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct String_1401B0520
{
    char aData[0x48];

    String_1401B0520(String_1401B0520&& other);   // 0x00000001401B0520
};

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14086B1C0
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    __forceinline explicit BasicAny_14086B1C0(String_1400AD430&& tValue)
    {
        String_1400AD430* pValue = &tValue;
        // the inlined operator new: the default allocator is installed on first use
        IAllocator* pAllocator = g_pAllocator;
        pStorage08 = nullptr;
        pfnVtable = &sub_0000000140549230;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_0000000141788AB8;
            g_pAllocator = pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        }
        void* pMemory = pAllocator->Allocate(0x48, 16);
        String_1401B0520* pNew = pMemory ? ::new (pMemory) String_1401B0520(static_cast<String_1401B0520&&>(*(String_1401B0520*)pValue)) : nullptr;
        pStorage08 = pNew;
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14086B1C0 : BasicAny_14086B1C0
{
    void (*pVtable)();              // 0x18
    TypeNode_140548580* pNode;      // 0x20

    __forceinline explicit MetaAny_14086B1C0(String_1400AD430&& tValue)
        : BasicAny_14086B1C0(static_cast<String_1400AD430&&>(tValue)), pVtable(&sub_000000014005F410),
          pNode((TypeNode_140548580*)sub_00000001405450C0())
    {
    }
};

// Builds a meta_any holding a string made from the first argument's text.
// 0x000000014086B1C0
MetaAny_14086B1C0 sub_000000014086B1C0(const char* const* ppArgs)
{
    return MetaAny_14086B1C0(String_1400AD430(*ppArgs));
}
