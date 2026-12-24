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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_000000014005D040(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, nLength);
    }
    String_000000014005D040(String_000000014005D040&& tOther);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
unsigned long long* sub_00000001407659D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407659D0

struct Handler_140C8E130
{
    virtual void Destroy(int nFlags);
};

struct BoundLocal_140C8E130;
struct Function_140C8E130
{
    unsigned long long nTag;                // 0x00
    unsigned long long nWord1;
    unsigned long long nWord2;
    unsigned long long nWord3;
    unsigned long long nWord4;

    Function_140C8E130(BoundLocal_140C8E130&& t);
    Function_140C8E130(const Function_140C8E130& tOther)
    {
        nTag = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
    }
    Function_140C8E130(Function_140C8E130&& tOther)
    {
        nTag = 1;
        sub_000000014007FF80(&nTag, &tOther.nTag);
    }
    __forceinline ~Function_140C8E130()
    {
        Handler_140C8E130* p = (*(const unsigned char*)&nTag & 1) ? (Handler_140C8E130*)(nTag & ~1ULL) : (Handler_140C8E130*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Pair_140C8E130
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct sub_0000000140BC82C0_Obj;
void sub_0000000140BC82C0(sub_0000000140BC82C0_Obj* pThis);   // 0x0000000140BC82C0

struct Bound_140C8FBA0
{
    String_000000014005D040 tText;          // 0x00
    Function_140C8E130 tFunction;           // 0x28
    void* pFirst;                           // 0x50
    void* pSecond;                          // 0x58
};

struct BoundLocal_140C8E130
{
    union { String_000000014005D040 tText; };
    union { Function_140C8E130 tFunction; };
    void* pFirst;
    void* pSecond;

    BoundLocal_140C8E130(const String_000000014005D040& t, const Function_140C8E130& f, const Pair_140C8E130& p)
    {
        new (&tText) String_000000014005D040(t.pData, t.nSize);
        new (&tFunction) Function_140C8E130(f);
        pFirst = p.pFirst;
        pSecond = p.pSecond;
    }
    BoundLocal_140C8E130(BoundLocal_140C8E130&& t)
    {
        new (&tText) String_000000014005D040(static_cast<String_000000014005D040&&>(t.tText));
        new (&tFunction) Function_140C8E130(static_cast<Function_140C8E130&&>(t.tFunction));
        pFirst = t.pFirst;
        pSecond = t.pSecond;
    }
    ~BoundLocal_140C8E130()
    {
        sub_0000000140BC82C0((sub_0000000140BC82C0_Obj*)this);
    }
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416AEDE0[];   // 0x00000001416AEDE0

struct CallableBase_140C8FBA0
{
    void** pVtbl;                           // 0x00

    CallableBase_140C8FBA0() : pVtbl(g_000000014162B7F8) {}
};

struct Callable_140C8FBA0 : CallableBase_140C8FBA0
{
    BoundLocal_140C8E130 tBound;            // 0x08

    Callable_140C8FBA0(BoundLocal_140C8E130&& t) : tBound(static_cast<BoundLocal_140C8E130&&>(t))
    {
        pVtbl = g_00000001416AEDE0;
    }
};

inline Function_140C8E130::Function_140C8E130(BoundLocal_140C8E130&& t)
{
    nTag = 1;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    void* pMemory = pfnAlloc(pAllocator, sizeof(Callable_140C8FBA0), 16);
    if (pMemory != this)
        nTag = (unsigned long long)pMemory | 1;
    new (pMemory) Callable_140C8FBA0(static_cast<BoundLocal_140C8E130&&>(t));
}

struct Object_140C8E130
{
    char pad00[0x18];
    const char* pName;                      // 0x18
    unsigned long long nNameLength;         // 0x20
    char pad28[0x18];
    unsigned long long aHandler[5];         // 0x40

    void SetHandler(Function_140C8E130 tFunction, Pair_140C8E130 tPair);
};

// 0x0000000140C8E130
void Object_140C8E130::SetHandler(Function_140C8E130 tFunction, Pair_140C8E130 tPair)
{
    String_000000014005D040 tName(pName, nNameLength);
    Function_140C8E130 tCallable(BoundLocal_140C8E130(tName, tFunction, tPair));
    sub_00000001407659D0(aHandler, &tCallable.nTag);
}
