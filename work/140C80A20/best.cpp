// iblis: std:c++17
// Calls the stored handler with its context, the two arguments, a copy of the string list and a callable that
// carries a copy of the stored value.
#include <new>

typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Erased_140C80A20
{
    virtual void Destroy(int nFlags);
};

// Holds one type-erased object: bit 0 set means a heap pointer, clear means the object lives in the slot itself.
struct Storage_140C80A20
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Erased_140C80A20* Get()
    {
        return (*(const unsigned char*)&tTagged.nValue & 1) ? (Erased_140C80A20*)(tTagged.nValue & ~1ull) : (Erased_140C80A20*)this;
    }
    ~Storage_140C80A20()
    {
        Erased_140C80A20* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

// A type byte and a type-erased object.
struct Value_140C80D50
{
    unsigned char nType;                    // 0x00
    Storage_140C80A20 tStorage;             // 0x08

    Value_140C80D50(const Value_140C80D50& other);   // 0x0000000140C80D50
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141792A08[];   // 0x0000000141792A08

struct Holder_140C80A20
{
    void** pVtbl;                           // 0x00
    unsigned char nType;                    // 0x08
    unsigned long long aStorage[5];         // 0x10

    Holder_140C80A20(Value_140C80D50&& t)
    {
        pVtbl = g_0000000141717548;
        nType = t.nType;
        sub_000000014006B8F0(aStorage, &t.tStorage.tTagged.nValue);
        pVtbl = g_0000000141792A08;
    }
};

struct Function_140C80A20
{
    Storage_140C80A20 tSlot;                // 0x00

    Function_140C80A20(Value_140C80D50&& t)
    {
        tSlot.tTagged.nValue = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (*(void* (***)(IAllocator_415AEB00*, size_t, size_t))pAllocator)[1];
        void* pWhere = pfnAlloc(pAllocator, sizeof(Holder_140C80A20), 16);
        if (pWhere != this)
            tSlot.tTagged.nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Holder_140C80A20((Value_140C80D50&&)t);
    }
};

struct String_140035890 { char* pData; unsigned long long nSize, nCapacity; char aBuffer[16]; };

struct Array_6818C0
{
    String_140035890* pData;                // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    ~Array_6818C0();
};
void sub_00000001406818C0(Array_6818C0* p, const String_140035890* pBegin, const String_140035890* pEnd);   // 0x00000001406818C0

struct Span_140C80A20
{
    const String_140035890* pData;          // 0x00
    unsigned long long nCount;              // 0x08
};

inline Array_6818C0 MakeArray_140C80A20(const Span_140C80A20& tSpan)
{
    Array_6818C0 tArray{};
    sub_00000001406818C0(&tArray, tSpan.pData, tSpan.pData + tSpan.nCount);
    return tArray;
}

typedef void (*Handler_140C80A20)(void* pContext, int nArg, void* pArg, Array_6818C0 tList, const Function_140C80A20& tFunction);

struct Object_140C80A20
{
    void** pVtbl;                           // 0x00
    Handler_140C80A20 pfnHandler;           // 0x08
    Value_140C80D50 tValue;                 // 0x10
    char unk0x40[0x18];                     // 0x40
    void* pContext;                         // 0x58

    void Invoke(const int& nArg, void* pArg, const Span_140C80A20& tList);
};

// 0x0000000140C80A20
void Object_140C80A20::Invoke(const int& nArg, void* pArg, const Span_140C80A20& tList)
{
    void* pHandlerContext = pContext;
    Handler_140C80A20 pfn = pfnHandler;
    Function_140C80A20 tFunction{ Value_140C80D50(tValue) };
    pfn(pHandlerContext, nArg, pArg, MakeArray_140C80A20(tList), tFunction);
}
