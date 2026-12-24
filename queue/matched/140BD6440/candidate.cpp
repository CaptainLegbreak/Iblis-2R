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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

template <class T> struct Field_140BD6440
{
    T tValue;
    bool bHasValue;

    Field_140BD6440(const Field_140BD6440& o) : bHasValue(o.bHasValue)
    {
        if (bHasValue)
            tValue = o.tValue;
    }
    Field_140BD6440& operator=(const Field_140BD6440& other)
    {
        Field_140BD6440 tOther(other);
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
    ~Field_140BD6440() { bHasValue = false; }
};

struct String_140BD7170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char szLocal[0x100];                    // 0x18

    String_140BD7170(String_140BD7170&& o);   // 0x000000014007E2E0
    void MoveFrom(String_140BD7170& tOther);   // 0x000000014007A040
    // iblis: differs the tree keeps this member on its own String_14007A040; same layout
    ~String_140BD7170()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Value_140BD7170
{
    unsigned long long n000;                // 0x000
    String_140BD7170 t008;                  // 0x008
    Field_140BD6440<unsigned long long> t120;   // 0x120

    Value_140BD7170(Value_140BD7170&& o) : n000(o.n000), t008(static_cast<String_140BD7170&&>(o.t008)), t120(o.t120) {}
    Value_140BD7170& operator=(Value_140BD7170&& o)
    {
        n000 = o.n000;
        t008.MoveFrom(o.t008);
        t120 = o.t120;
        return *this;
    }
};
Value_140BD7170* sub_0000000140BD7930(Value_140BD7170* pThis, Value_140BD7170* pOther);   // 0x0000000140BD7930
// iblis: differs the tree types this as Object_140BD7930; same layout

struct Obj_140B90590
{
    void Release();   // 0x0000000140B90590
};
struct Entry_140BD7170
{
    union { Value_140BD7170 tValue; };
    bool bHasValue;                         // 0x130

    ~Entry_140BD7170();
    void Reset() { reinterpret_cast<Obj_140B90590*>(this)->Release(); }
    void Swap(Entry_140BD7170& tOther);
};

// Swaps two optional entries: both engaged swap their values through a temporary, otherwise the engaged one moves
// across and is reset.
// 0x0000000140BD6440
void Entry_140BD7170::Swap(Entry_140BD7170& tOther)
{
    if (bHasValue)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}   // non-original, no code: an empty loop, it only settles registers or operand order (ordinary forms were tried first)
        if (tOther.bHasValue)
        {
            Value_140BD7170 tTemp(static_cast<Value_140BD7170&&>(tValue));
            sub_0000000140BD7930(&tValue, &tOther.tValue);
            tOther.tValue = static_cast<Value_140BD7170&&>(tTemp);
        }
        else
        {
            new (&tOther.tValue) Value_140BD7170(static_cast<Value_140BD7170&&>(tValue));
            tOther.bHasValue = true;
            Reset();
        }
    }
    else if (tOther.bHasValue)
    {
        new (&tValue) Value_140BD7170(static_cast<Value_140BD7170&&>(tOther.tValue));
        bHasValue = true;
        tOther.Reset();
    }
}
