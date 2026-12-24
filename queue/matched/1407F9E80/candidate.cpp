// iblis: std:c++17
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// EnTT meta: meta_getter<Type, &Type::member> for one data member: a meta_any holding a copy of the member, or an
// empty one when the instance is not a Type. The handle is taken by value and destroyed here.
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
};

typedef void* (*AnyVtable_1404D9D30)(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);

int sub_0000000140078600();   // 0x0000000140078600
void* sub_00000001405587B0(int nOp, const MetaAny_1404D9D30* pAny, void* pOther);   // 0x00000001405587B0
void sub_0000000140063C80();   // 0x0000000140063C80
struct Object_14050ABB0;
Object_14050ABB0* sub_000000014050ABB0();   // 0x000000014050ABB0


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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510



struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 0x30B-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140064800
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0x9B];             // 0x18

    String_140064800(const char* pText);   // 0x0000000140064800
    ~String_140064800()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct String_14025D300
{
    char aData[0xB8];

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1407F9E80
{
    AnyVtable_1404D9D30 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    __forceinline explicit BasicAny_1407F9E80(String_140064800&& tValue)
    {
        String_140064800* pValue = &tValue;
        // the inlined operator new: the default allocator is installed on first use
        IAllocator* pAllocator = g_pAllocator;
        pStorage08 = nullptr;
        pfnVtable = &sub_00000001405587B0;
        if (!pAllocator)
        {
            g_DefaultAllocator.pVtbl = g_000000014169B820;
            g_pAllocator = pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
        }
        void* pMemory = pAllocator->Allocate(0xB8, 16);
        String_14025D300* pNew = pMemory ? ::new (pMemory) String_14025D300(static_cast<String_14025D300&&>(*(String_14025D300*)pValue)) : nullptr;
        pStorage08 = pNew;
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_1407F9E80 : BasicAny_1407F9E80
{
    void (*pVtable)();              // 0x18
    TypeNode_1404D9D30* pNode;      // 0x20

    __forceinline explicit MetaAny_1407F9E80(String_140064800&& tValue)
        : BasicAny_1407F9E80(static_cast<String_140064800&&>(tValue)), pVtable(&sub_0000000140063C80),
          pNode((TypeNode_1404D9D30*)sub_000000014050ABB0())
    {
    }
};

// Builds a meta_any holding a string made from the first argument's text.
// 0x00000001407F9E80
MetaAny_1407F9E80 sub_00000001407F9E80(const char* const* ppArgs)
{
    return MetaAny_1407F9E80(String_140064800(*ppArgs));
}
