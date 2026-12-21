// Binds a callable, the object's name and a pointer pair into one new callable and installs it at +0x40.
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_000000014005D060(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    String_000000014005D060(String_000000014005D060&& tOther);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
unsigned long long* sub_00000001407D6AF0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407D6AF0

struct Handler_140D10B40
{
    virtual void Destroy(int nFlags);
};

struct BoundLocal_140D10B40;
struct Function_140D10B40
{
    unsigned long long nTag;                // 0x00
    unsigned long long nWord1;
    unsigned long long nWord2;
    unsigned long long nWord3;
    unsigned long long nWord4;

    Function_140D10B40(BoundLocal_140D10B40&& t);
    Function_140D10B40(const Function_140D10B40& tOther)
    {
        nTag = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
    }
    Function_140D10B40(Function_140D10B40&& tOther)
    {
        nTag = 1;
        sub_000000014008F8C0(&nTag, &tOther.nTag);
    }
    __forceinline ~Function_140D10B40()
    {
        Handler_140D10B40* p = (*(const unsigned char*)&nTag & 1) ? (Handler_140D10B40*)(nTag & ~1ULL) : (Handler_140D10B40*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Pair_140D10B40
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct sub_0000000140C436F0_Obj;
void sub_0000000140C436F0(sub_0000000140C436F0_Obj* pThis);   // 0x0000000140C436F0

struct Bound_140D12600
{
    String_000000014005D060 tText;          // 0x00
    Function_140D10B40 tFunction;           // 0x28
    void* pFirst;                           // 0x50
    void* pSecond;                          // 0x58
};

struct BoundLocal_140D10B40
{
    union { String_000000014005D060 tText; };
    union { Function_140D10B40 tFunction; };
    void* pFirst;
    void* pSecond;

    BoundLocal_140D10B40(const String_000000014005D060& t, const Function_140D10B40& f, const Pair_140D10B40& p)
    {
        new (&tText) String_000000014005D060(t.pData, t.nSize);
        new (&tFunction) Function_140D10B40(f);
        pFirst = p.pFirst;
        pSecond = p.pSecond;
    }
    BoundLocal_140D10B40(BoundLocal_140D10B40&& t)
    {
        new (&tText) String_000000014005D060(static_cast<String_000000014005D060&&>(t.tText));
        new (&tFunction) Function_140D10B40(static_cast<Function_140D10B40&&>(t.tFunction));
        pFirst = t.pFirst;
        pSecond = t.pSecond;
    }
    ~BoundLocal_140D10B40()
    {
        sub_0000000140C436F0((sub_0000000140C436F0_Obj*)this);
    }
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179C298[];   // 0x000000014179C298

struct CallableBase_140D12600
{
    void** pVtbl;                           // 0x00

    CallableBase_140D12600() : pVtbl(g_0000000141717548) {}
};

struct Callable_140D12600 : CallableBase_140D12600
{
    BoundLocal_140D10B40 tBound;            // 0x08

    Callable_140D12600(BoundLocal_140D10B40&& t) : tBound(static_cast<BoundLocal_140D10B40&&>(t))
    {
        pVtbl = g_000000014179C298;
    }
};

inline Function_140D10B40::Function_140D10B40(BoundLocal_140D10B40&& t)
{
    nTag = 1;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_140D12600), 16);
    if (pMemory != this)
        nTag = (unsigned long long)pMemory | 1;
    new (pMemory) Callable_140D12600(static_cast<BoundLocal_140D10B40&&>(t));
}

struct Object_140D10B40
{
    char pad00[0x18];
    const char* pName;                      // 0x18
    unsigned long long nNameLength;         // 0x20
    char pad28[0x18];
    unsigned long long aHandler[5];         // 0x40

    void SetHandler(Function_140D10B40 tFunction, Pair_140D10B40 tPair);
};

// 0x0000000140D10B40
void Object_140D10B40::SetHandler(Function_140D10B40 tFunction, Pair_140D10B40 tPair)
{
    String_000000014005D060 tName(pName, nNameLength);
    Function_140D10B40 tCallable(BoundLocal_140D10B40(tName, tFunction, tPair));
    sub_00000001407D6AF0(aHandler, &tCallable.nTag);
}
