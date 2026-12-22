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
struct Callable_1401AE050;
void sub_00000001401AE050(Callable_1401AE050* pFirst, Callable_1401AE050* pSecond);   // 0x00000001401AE050

template <class T>
inline void Swap_140548580(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}


// A string with its buffer inside: 0xB8 bytes. The copy constructor is out of line.
struct FixedString_1408A8B80
{
    char aData[0xB8];

    FixedString_1408A8B80(const FixedString_1408A8B80& other);   // 0x0000000140111C30
    // iblis: differs it is the copy constructor, which returns the string
    __forceinline static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

// basic_any: the operation table and 16 bytes of storage.
struct BasicAny_1408A8B80
{
    AnyVtable_140548580 pfnVtable;  // 0x00
    void* pStorage08;               // 0x08
    void* pStorage10;               // 0x10

    struct MoveTag {};
    __forceinline explicit BasicAny_1408A8B80(MoveTag)
    {
        pfnVtable = (AnyVtable_140548580)&sub_0000000140087430;
        _ReadWriteBarrier();
        pStorage08 = nullptr;
    }
    __forceinline BasicAny_1408A8B80()
    {
        pfnVtable = (AnyVtable_140548580)&sub_0000000140087430;
        pStorage08 = nullptr;
    }
    __forceinline explicit BasicAny_1408A8B80(const FixedString_1408A8B80& tValue)
        : pStorage08(nullptr)
    {
        const FixedString_1408A8B80* pValue = &tValue;
        pfnVtable = &sub_00000001405C7360;
        FixedString_1408A8B80* pNew = new FixedString_1408A8B80(*pValue);
        pStorage08 = pNew;
    }
};

// meta_any: a basic_any, its own vtable and the meta type node.
struct MetaAny_140548580 : BasicAny_1408A8B80
{
    void (*pVtable)();              // 0x18
    TypeNode_140548580* pNode;      // 0x20

    __forceinline MetaAny_140548580()
        : BasicAny_1408A8B80(), pVtable(nullptr), pNode(nullptr)
    {
    }
    __forceinline explicit MetaAny_140548580(const FixedString_1408A8B80& tValue)
        : BasicAny_1408A8B80(tValue), pVtable(&sub_000000014005F410),
          pNode((TypeNode_140548580*)sub_00000001405795C0())
    {
    }
    __forceinline MetaAny_140548580(MetaAny_140548580&& other)
        : BasicAny_1408A8B80(BasicAny_1408A8B80::MoveTag()), pVtable(nullptr), pNode(nullptr)
    {
        sub_00000001401AE050((Callable_1401AE050*)this, (Callable_1401AE050*)&other);
        Swap_140548580(pVtable, other.pVtable);
        Swap_140548580(pNode, other.pNode);
    }
    __forceinline ~MetaAny_140548580()
    {
        if (pNode && pNode->pfnDtor)
            pNode->pfnDtor(pfnVtable(ANY_OP_REF, this, nullptr));
        pfnVtable(ANY_OP_DESTROY, this, nullptr);
    }
};

// meta_handle: a meta_any that refers to the instance.
struct MetaHandle_1408A8B80
{
    MetaAny_140548580 tAny;
};

struct Any_1408BBBF0;
const void* sub_00000001408BBBF0(const Any_1408BBBF0* pAny);   // 0x00000001408BBBF0

// The class as this getter sees it: the member at 0x110.
struct Class_1408A8B80
{
    char unk0x00[0x110];
    FixedString_1408A8B80 tMember;
};

// 0x00000001408A8B80
MetaAny_140548580 sub_00000001408A8B80(MetaHandle_1408A8B80 tInstance)
{
    const Class_1408A8B80* pClass = (const Class_1408A8B80*)sub_00000001408BBBF0(reinterpret_cast<const Any_1408BBBF0*>(&tInstance.tAny));
    return pClass ? MetaAny_140548580(pClass->tMember) : MetaAny_140548580();
}

