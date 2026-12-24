// iblis: std:c++17
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

template <class T> struct Field_140C51880
{
    T tValue;
    bool bHasValue;

    Field_140C51880(const Field_140C51880& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    Field_140C51880& operator=(const Field_140C51880& other)
    {
        Field_140C51880 tOther(other);
        if (tOther.bHasValue && bHasValue)
        {
            tValue = tOther.tValue;
        }
        else if (tOther.bHasValue)
        {
            tValue = tOther.tValue;
            bHasValue = true;
        }
        else if (bHasValue)
        {
            bHasValue = false;
        }
        return *this;
    }
    ~Field_140C51880() { bHasValue = false; }
};

struct String_140C525B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x100];                    // 0x18

    String_140C525B0(String_140C525B0&& o);   // 0x000000014008D9D0
    void MoveFrom(String_140C525B0& tOther);   // 0x0000000140088E90
    // iblis: differs the tree keeps this member on its own String_140088E90; same layout
    ~String_140C525B0()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Value_140C525B0
{
    unsigned long long n000;                // 0x000
    String_140C525B0 t008;                  // 0x008
    Field_140C51880<unsigned long long> t120;   // 0x120

    Value_140C525B0(Value_140C525B0&& o) : n000(o.n000), t008(static_cast<String_140C525B0&&>(o.t008)), t120(o.t120) {}
    Value_140C525B0& operator=(Value_140C525B0&& o)
    {
        n000 = o.n000;
        t008.MoveFrom(o.t008);
        t120 = o.t120;
        return *this;
    }
};
Value_140C525B0* sub_0000000140C52D70(Value_140C525B0* pThis, Value_140C525B0* pOther);   // 0x0000000140C52D70
// iblis: differs the tree types this as Object_140C52D70; same layout

struct Obj_140C0B260
{
    void Release();   // 0x0000000140C0B260
};
struct Entry_140C525B0
{
    union { Value_140C525B0 tValue; };
    bool bHasValue;                         // 0x130

    ~Entry_140C525B0();
    void Reset() { reinterpret_cast<Obj_140C0B260*>(this)->Release(); }
    void Swap(Entry_140C525B0& tOther);
};

// Swaps two optional entries: both engaged swap their values through a temporary, otherwise the engaged one moves
// across and is reset.
// 0x0000000140C51880
void Entry_140C525B0::Swap(Entry_140C525B0& tOther)
{
    if (bHasValue)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: an empty loop, it only settles registers or operand order (ordinary forms were tried first)
        if (tOther.bHasValue)
        {
            Value_140C525B0 tTemp(static_cast<Value_140C525B0&&>(tValue));
            sub_0000000140C52D70(&tValue, &tOther.tValue);
            tOther.tValue = static_cast<Value_140C525B0&&>(tTemp);
        }
        else
        {
            new (&tOther.tValue) Value_140C525B0(static_cast<Value_140C525B0&&>(tValue));
            tOther.bHasValue = true;
            Reset();
        }
    }
    else if (tOther.bHasValue)
    {
        new (&tValue) Value_140C525B0(static_cast<Value_140C525B0&&>(tOther.tValue));
        bHasValue = true;
        tOther.Reset();
    }
}
