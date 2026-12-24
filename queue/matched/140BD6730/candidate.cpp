// iblis: std:c++17
#include <new>
#include <utility>

struct String_1407496C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x32];                         // 0x18

    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0
};

// A 0x118-byte value moved by 0x14007E2E0.
struct Value_14007E2E0
{
    unsigned long long a[0x118 / 8];

    Value_14007E2E0(Value_14007E2E0&& other);   // 0x000000014007E2E0
};

// An optional value: storage, then the flag that says it holds one.
template <class T>
struct Optional_140BD6CB0
{
    alignas(T) char aStorage[sizeof(T)];
    bool bEngaged;

    Optional_140BD6CB0(Optional_140BD6CB0&& other)
        : bEngaged(other.bEngaged)
    {
        if (bEngaged)
            new (aStorage) T(std::move(*reinterpret_cast<T*>(other.aStorage)));
    }
};

struct Record_140BD6CB0
{
    unsigned long long n00;                         // 0x00
    int n08;                                        // 0x08
    Optional_140BD6CB0<String_1407496C0> tName;     // 0x10
    Optional_140BD6CB0<String_1407496C0> tLabel;    // 0x68
    unsigned long long nC0;                         // 0xC0
    int nC8;                                        // 0xC8
    int nCC;                                        // 0xCC
    int nD0;                                        // 0xD0
    Optional_140BD6CB0<unsigned long long> tD8;     // 0xD8
    Optional_140BD6CB0<Value_14007E2E0> tValue;     // 0xE8
    int n208;                                       // 0x208
    int n20C;                                       // 0x20C
    Optional_140BD6CB0<int> t210;                   // 0x210
    bool b218;                                      // 0x218

    Record_140BD6CB0(Record_140BD6CB0&& other);   // 0x0000000140BD6CB0
    Record_140BD6CB0& operator=(Record_140BD6CB0&& other);   // 0x0000000140BD7B70
    ~Record_140BD6CB0();   // 0x0000000140B90780
    // iblis: differs the record's destructor, which the registry has as a free function on the object
};


// An optional record: the record, then whether one is held.
struct OptionalRecord_140BD6730
{
    union
    {
        Record_140BD6CB0 tValue;
    };
    bool bEngaged;                                  // 0x220

    ~OptionalRecord_140BD6730() {}

    void Reset()
    {
        if (bEngaged)
            tValue.~Record_140BD6CB0();
        bEngaged = false;
    }
};

// Swaps two optional records: swaps the records when both hold one, otherwise moves the one held into the other.
// 0x0000000140BD6730
void sub_0000000140BD6730(OptionalRecord_140BD6730* pThis, OptionalRecord_140BD6730* pOther)
{
    if (pThis->bEngaged && pOther->bEngaged)
    {
        Record_140BD6CB0 tTemp(std::move(pThis->tValue));
        pThis->tValue = std::move(pOther->tValue);
        pOther->tValue = std::move(tTemp);
    }
    else if (pThis->bEngaged)
    {
        new (&pOther->tValue) Record_140BD6CB0(std::move(pThis->tValue));
        pOther->bEngaged = true;
        pThis->Reset();
    }
    else if (pOther->bEngaged)
    {
        new (&pThis->tValue) Record_140BD6CB0(std::move(pOther->tValue));
        pThis->bEngaged = true;
        pOther->Reset();
    }
}
