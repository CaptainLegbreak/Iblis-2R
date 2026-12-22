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
void* sub_00000001405C7360(int nOp, const MetaAny_140548580* pAny, void* pOther);   // 0x00000001405C7360
void sub_000000014005F410();   // 0x000000014005F410
struct Object_1405795C0;
Object_1405795C0* sub_00000001405795C0();   // 0x00000001405795C0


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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780



struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 0x30B-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140069D50
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    String_140069D50(const char* pText);   // 0x0000000140069D50
    ~String_140069D50()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct String_1402A5050
{
    char aData[0xB8];

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_14086B0C0
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    __forceinline explicit BasicAny_14086B0C0(String_140069D50&& tValue)
    {
        String_140069D50* pValue = &tValue;
        // the inlined operator new: the default allocator is installed on first use
        IAllocator* pAllocator = g_0000000141F2E780;
        pStorage08 = nullptr;
        pfnVtable = &sub_00000001405C7360;
        if (!pAllocator)
        {
            g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
            g_0000000141F2E780 = pAllocator = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
        }
        void* pMemory = pAllocator->Allocate(0xB8, 16);
        String_1402A5050* pNew = pMemory ? ::new (pMemory) String_1402A5050(static_cast<String_1402A5050&&>(*(String_1402A5050*)pValue)) : nullptr;
        pStorage08 = pNew;
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_14086B0C0 : BasicAny_14086B0C0
{
    void (*pVtable)();              // 0x18
    TypeNode_140548580* pNode;      // 0x20

    __forceinline explicit MetaAny_14086B0C0(String_140069D50&& tValue)
        : BasicAny_14086B0C0(static_cast<String_140069D50&&>(tValue)), pVtable(&sub_000000014005F410),
          pNode((TypeNode_140548580*)sub_00000001405795C0())
    {
    }
};

// Builds a meta_any holding a string made from the first argument's text.
// 0x000000014086B0C0
MetaAny_14086B0C0 sub_000000014086B0C0(const char* const* ppArgs)
{
    return MetaAny_14086B0C0(String_140069D50(*ppArgs));
}
